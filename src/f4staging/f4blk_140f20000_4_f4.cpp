// src/f4staging/f4blk_140f20000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x140f24590
namespace f4m_140f24590 {
void* operator new(unsigned __int64 aSize);

// src: PC_PDB_2019 0x140f24590 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout names of the stand-in types;
// untouched ranges are gaps named by their offset)

class Actor;
class bhkCharacterController;
class MovementMessage;
class NiPoint3;
class BSPathingLocation;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (enumeration, the enumerator the code passes)
enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3,
    PROCESS_TYPE_COUNT = 4
};

// src: PDB 1.10.155 (enumeration, the enumerator IsActor checks)
enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

// src: PDB 1.10.155 (IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member pPtr, the constructors with their parameters aRhs and apRhs, the
// converting constructor and its parameter aRhs, the destructor, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apRhs) : pPtr(apRhs) { RefCountPolicy<T>::Acquire(apRhs); }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }

    template <class TOther>
    BSTSmartPointer(const BSTSmartPointer<TOther, RefCountPolicy>& aRhs) : pPtr(aRhs.pPtr)
    {
        RefCountPolicy<T>::Acquire(aRhs.pPtr);
    }

    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class template, the constructors with their parameter aiVal, the member)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(unsigned int aiVal) : iBits(aiVal) {}

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, the base, the constructors with their parameters ahThat and aiVal)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(unsigned int aiVal) : Handle(aiVal) {}
};

// IMovementMessageInterface::TypeString (src: PDB 1.10.155); a .data global with no name in the shared map
extern const BSFixedString DAT_1465946a0;

// src: PDB 1.10.155 (the destructor)
class IMovementInterface
{
public:
    virtual ~IMovementInterface();
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 4 (the GetInterface overload group
// in descending slot order) and the member template GetInterface)
class IMovementControllerRegisterInterface : public IMovementInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString& arInterfaceType, IMovementInterface& arInterface);
    virtual IMovementInterface* GetInterface(const BSFixedString& arInterfaceType);
    virtual const IMovementInterface* GetInterface(const BSFixedString& arInterfaceType) const;
    virtual void UnregisterInterface(const BSFixedString& arInterfaceType);

    template <class T>
    T* GetInterface()
    {
        return static_cast<T*>(GetInterface(T::QClassType()));
    }
};

// src: PDB 1.10.155 (bases, the destructor, the size, 0x120)
class MovementControllerAI : public IMovementControllerRegisterInterface, public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerAI();

    unsigned char unknown010[0x110];
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 3 and QClassType)
class IMovementMessageInterface : public IMovementInterface
{
public:
    virtual ~IMovementMessageInterface();
    virtual void PostWarpToMessage(const BSPathingLocation&, const NiPoint3&);
    virtual void PostMessageA(const BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspMessage);
    virtual void SendMessageA(const MovementMessage&);

    static const BSFixedString& QClassType() { return DAT_1465946a0; }
};

// src: PDB 1.10.155 (bases, the destructor, the size, 0x1a8)
class MovementControllerNPC : public MovementControllerAI, public IMovementMessageInterface
{
public:
    virtual ~MovementControllerNPC();

    unsigned char unknown128[0x80];
};

// src: PDB 1.10.155 (bases, IsActor, the member cFormType at its offset, the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

    Actor* IsActor();

    unsigned char unknown008[0x12];
    unsigned char cFormType;
    unsigned char unknown01b[0x5];
};

// src: PDB 1.10.155 (base, the size, 0x110)
class TESObjectREFR : public TESForm
{
public:
    unsigned char unknown020[0xf0];
};

// src: PDB 1.10.155 (base, the members used with their parameters, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    PROCESS_TYPE GetDesiredProcessLevel() const;
    bool ShouldAIProcessActor();
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();

    unsigned char unknown110[0x380];
};

// src: PDB 1.10.155 (IsActor)
inline Actor* TESForm::IsActor()
{
    if (cFormType == ACHR_ID)
        return static_cast<Actor*>(this);
    return 0;
}

// src: PDB 1.10.155 (the member pUserData at its offset, the size, 0x450)
class bhkCharacterController
{
public:
    unsigned char unknown000[0x3e0];
    void* pUserData;
    unsigned char unknown3e8[0x68];
};

// src: PDB 1.10.155 (base, the destructor, virtual slot 1, the size, 0x8)
class bhkCharacterCollisionHandler
{
public:
    virtual ~bhkCharacterCollisionHandler();
    virtual void HandleCharacterCollision(bhkCharacterController&, bhkCharacterController&) = 0;
};

// src: PDB 1.10.155 (base, the destructor, the member bSendMessages at its offset, the size, 0x10)
class CharacterCollisionHandler : public bhkCharacterCollisionHandler
{
public:
    virtual ~CharacterCollisionHandler();
    virtual void HandleCharacterCollision(bhkCharacterController& arFirstController, bhkCharacterController& arSecondController);

    unsigned char unknown008[0x2];
    bool bSendMessages;
    unsigned char unknown00b[0x5];
};

// src: PDB 1.10.155 (base, the size, 0x10)
class MovementMessage : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementMessage();
    virtual unsigned int GetMessageType() const;
    virtual unsigned int GetType() const = 0;

    unsigned char unknown00c[0x4];
};

// src: PDB 1.10.155 (base, the constructor with its parameter, the destructor, virtual slot 2,
// the member hOtherActor, the size, 0x18)
class MovementMessageActorCollision : public MovementMessage
{
public:
    MovementMessageActorCollision(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahOtherActor);

    virtual ~MovementMessageActorCollision();
    virtual unsigned int GetType() const;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOtherActor;
};

// src: PC_PDB_2019 0x140f24590
void CharacterCollisionHandler::HandleCharacterCollision(bhkCharacterController& arFirstController, bhkCharacterController& arSecondController)
{
    if (!bSendMessages)
        return;

    TESForm* pFirstForm = static_cast<TESForm*>(arFirstController.pUserData);
    TESForm* pSecondForm = static_cast<TESForm*>(arSecondController.pUserData);
    Actor* pFirstActor = pFirstForm ? pFirstForm->IsActor() : 0;
    Actor* pSecondActor = pSecondForm ? pSecondForm->IsActor() : 0;
    if (!pFirstActor || !pSecondActor)
        return;

    if (pSecondActor->GetDesiredProcessLevel() != PROCESS_TYPE_HIGH)
        return;
    if (!pSecondActor->ShouldAIProcessActor())
        return;

    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController = pSecondActor->QMovementControllerNPC();
    if (spMovementController.GetPtr())
    {
        IMovementMessageInterface* pMessageInterface = spMovementController->GetInterface<IMovementMessageInterface>();
        if (pMessageInterface)
        {
            BSTSmartPointer<MovementMessageActorCollision, BSTSmartPointerIntrusiveRefCount> spCollisionMessage(
                new MovementMessageActorCollision(pFirstActor->GetActorHandle()));
            pMessageInterface->PostMessageA(spCollisionMessage);
        }
    }
}
}   // namespace f4m_140f24590
