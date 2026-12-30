// Functions of game/ai/combat/CombatArea in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "types/TESObjectCELL.h"

// @f4 0x140ffbdf0  game/ai/combat/CombatArea.cpp:317
namespace ns_CombatAreaReference_Update {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: reasoned name (whether two points differ in any coordinate)
// Q14: the coordinates are read as an array of three floats; written as x, y and z member reads the same compares
// get other xmm registers for the three coordinates.
inline bool operator!=(const NiPoint3& arLeft, const NiPoint3& arRight)
{
    const float* pLeft = &arLeft.x;
    const float* pRight = &arRight.x;
    return pLeft[0] != pRight[0] || pLeft[1] != pRight[1] || pLeft[2] != pRight[2];
}

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; 0x110 bytes)
// src: modding-community layout (its position at d0)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f1d0
    TESForm* GetSpace() const;

    // src: reasoned name (where the reference stands)
    const NiPoint3& GetLocation() const { return location; }

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    // Takes over the reference the pointer already holds.
    explicit BSScopedHandleRef(T* apObject) { this->m_pObject = apObject; }
    ~BSScopedHandleRef() { this->m_pObject->DecRefCount(); }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68)
class CombatController
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t Map_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t Map_pTable;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t pCombatGroup;                     // 40
    uint64_t pCombatState;                     // 48
    uint64_t pCombatInventory;                     // 50
    uint64_t pCombatBlackboard;                     // 58
    uint64_t pBehaviorController;                     // 60
    BSPointerHandle<TESObjectREFR> hAttacker;   // 68
};

// src: reasoned name (the current time of the AI clock)
extern float AITimer_fTimer;

// src: PC_PDB_2019 (AITimer)
// src: reasoned layout (the time it was started at 0, how long it runs at 4)
class AITimer
{
public:
    // src: reasoned name (whether the time has run out)
    bool IsExpired() const { return AITimer_fTimer - fStart >= fTarget; }

    // src: reasoned name (starts the timer now for the given time)
    void Start(float afTime)
    {
        fStart = AITimer_fTimer;
        fTarget = afTime;
    }

    float fStart;                       // 00
    float fTarget;                      // 04
};

// src: PC_PDB_2019 (CombatMathUtilities::GenericShape)
namespace CombatMathUtilities
{
class GenericShape;

// src: reasoned name (one entry per shape type: how to find the centre of a shape of that type)
struct ShapeTypeFunctions
{
    void* pUnk00;                                                           // 00
    void (*pGetCenter)(const GenericShape* apShape, NiPoint3* apCenter);   // 08
    void* pUnk10;                                                           // 10
    void* pUnk18;                                                           // 18
    void* pUnk20;                                                           // 20
    void* pUnk28;                                                           // 28
    void* pUnk30;                                                           // 30
    void* pUnk38;                                                           // 38
};
}

// src: reasoned name (the functions of every shape type)
extern CombatMathUtilities::ShapeTypeFunctions* CombatMathUtilities_pShapeDataArray;
// src: reasoned name (the centre of a shape without a type)
extern NiPoint3 NiPoint3_ZERO;

namespace CombatMathUtilities
{
class GenericShape
{
public:
    // src: reasoned name (whether the shape has a type)
    bool IsValid() const { return eType < 0xff; }

    // src: reasoned name (finds the centre of the shape; false when the shape has no type)
    // Q14: the validity is returned here and tested at the call; a void getter followed by a separate IsValid()
    // test computes the two call arguments in the other order.
    bool GetCenter(NiPoint3& arCenter) const
    {
        if (eType < 0xff)
            CombatMathUtilities_pShapeDataArray[eType].pGetCenter(this, &arCenter);
        else
            arCenter = NiPoint3_ZERO;
        return IsValid();
    }

    uint16_t unk0;                      // 0
    uint8_t eType;                      // 2
};
}

// src: PC_PDB_2019 (CombatArea)
// src: reasoned layout (its combat controller at 10, an active flag at 2c)
class CombatArea
{
public:
    virtual ~CombatArea();

    uint64_t unk08;                     // 08
    CombatController* pCombatController;    // 10
    uint64_t pOwner;                     // 18
    uint64_t unk20;                     // 20
    uint32_t ePriority;                     // 28
    bool bActive;                       // 2c
};

// src: PC_PDB_2019 (CombatAreaShape: its CombatArea base is at 0)
// src: reasoned layout (the shape at 30, the space of the shape at d0)
class CombatAreaShape : public CombatArea
{
protected:
    // src: PC_PDB_2019 0x140ffbc10
    void SetShapeLocation(const NiPoint3& arLocation);

public:
    CombatMathUtilities::GenericShape Shape;    // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    TESForm* pSpace;                    // d0
};

// src: PC_PDB_2019 (CombatAreaReference: its CombatAreaShape base is at 0)
class CombatAreaReference : public CombatAreaShape
{
public:
    virtual void Update();

    BSPointerHandle<TESObjectREFR> hRef;    // d8
    AITimer UpdateRefTimer;                 // dc
};

// src: PC_PDB_2019 0x140ffbdf0
void CombatAreaReference::Update()
{
    // Follow the reference only every quarter second.
    if (UpdateRefTimer.IsExpired()) {
        if (hRef.m_handle.m_handle) {
            NiPointer<TESObjectREFR> spfound;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spfound);
            if (!spfound) {
                // The reference is gone: the area is no longer active.
                bActive = false;
            } else {
                BSScopedHandleRef<TESObjectREFR> spref(spfound.m_pObject);
                // When the reference is the combat attacker, the shape is left where it is.
                if (hRef.m_handle.m_handle != pCombatController->hAttacker.m_handle.m_handle) {
                    // Move the shape to the reference when the reference has moved away from its centre.
                    NiPoint3 shapeLocation;
                    if (Shape.GetCenter(shapeLocation) && shapeLocation != spref->GetLocation()) {
                        SetShapeLocation(spref->GetLocation());
                        pSpace = spref->GetSpace();
                    }
                }
            }
        }
        UpdateRefTimer.Start(0.25f);
    }
}
}   // namespace ns_CombatAreaReference_Update
