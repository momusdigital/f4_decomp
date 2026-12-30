// Functions of game/ai/animation/AnimationEventHandlers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "Actor.h"
#include "BSFixedString.h"
#include "shared/FixedString.h"

// @f4 0x140f82950
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_EjectShellCasingHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_EjectShellCasingHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_EjectShellCasingHandler

// @f4 0x140f829a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_EnableCharacterBumperHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_EnableCharacterBumperHandler_IHandlerFunctor_Actor_BSFixedString_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* object, uint32_t flags)
{
    object->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_EnableCharacterBumperHandler

// @f4 0x140f829f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_EnableCharacterPitchHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EnableCharacterPitchHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VEnableCharacterPitchHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_EnableCharacterPitchHandler

// @f4 0x140f82a40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_EnableCollisionHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_EnableCollisionHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_EnableCollisionHandler

// @f4 0x140f82a90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_EndSummonAnimationHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_EndSummonAnimationHandler_IHandlerFunctor_Actor_BSFixedString_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* object, uint32_t flags)
{
    object->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_EndSummonAnimationHandler

// @f4 0x140f82ae0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FaceEmotionalIdleHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FaceEmotionalIdleHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FaceEmotionalIdleHandler

// @f4 0x140f82b30
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightActionEndHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightActionEndHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightActionEndHandler

// @f4 0x140f82b80
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightActionEntryEndHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightActionEntryEndHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightActionEntryEndHandler

// @f4 0x140f82bd0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightActionGrabHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightActionGrabHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightActionGrabHandler

// @f4 0x140f82c20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightActionHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightActionHandler_IHandlerFunctor_Actor_BSFixedString_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* object, uint32_t flags)
{
    object->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightActionHandler

// @f4 0x140f82c70
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightActionReleaseHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightActionReleaseHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightActionReleaseHandler

// @f4 0x140f82cc0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightCrashLandStartHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightCrashLandStartHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightCrashLandStartHandler

// @f4 0x140f82d10
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightCruisingHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<FlightCruisingHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightCruisingHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightCruisingHandler

// @f4 0x140f82d60
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightHoveringHandler {
// Virtual slot 0 (scalar deleting destructor) of the flight-hovering handler creator: runs the creator base
// destructor and, when bit 0 of a_flags is set, returns the object to the pooled heap.


struct HeapPool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void MemoryManager_Deallocate(void* a_memory, int32_t a_flags);
};

extern HeapPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

template <class T, class Arg>
class IHandlerFunctor;  // src: RTTI

template <class T>
class IBSTCreator  // src: RTTI
{
public:
	virtual ~IBSTCreator() {}
	virtual T* Create();
};

class FlightHoveringHandlerCreator : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >
{
public:
	FlightHoveringHandlerCreator* BSTDerivedCreator_scalar_deleting_dtor_FlightHoveringHandler(uint32_t a_flags);
};

FlightHoveringHandlerCreator* FlightHoveringHandlerCreator::BSTDerivedCreator_scalar_deleting_dtor_FlightHoveringHandler(uint32_t a_flags)
{
	this->IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >::~IBSTCreator();
	if (a_flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this, 0);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightHoveringHandler

// @f4 0x140f82db0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightLandEndHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightLandEndHandler_IHandlerFunctor_Actor_BSFixedString_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* object, uint32_t flags)
{
    object->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightLandEndHandler

// @f4 0x140f82e00
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightLandHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightLandHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightLandHandler

// @f4 0x140f82e50
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightLandingHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightLandingHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightLandingHandler

// @f4 0x140f82ea0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightPerchingHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_FlightPerchingHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightPerchingHandler

// @f4 0x140f82ef0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightTakeOffHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightTakeOffHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VFlightTakeOffHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_FlightTakeOffHandler

// @f4 0x140f82f40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_GetUpEndHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_GetUpEndHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_GetUpEndHandler

// @f4 0x140f82f90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_GetUpStartHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<GetUpStartHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_GetUpStartHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_GetUpStartHandler

// @f4 0x140f82fe0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_GunDownStateChangeHandler {
struct Creator
{
    const void* const* vtable;
};

struct MemoryManager;
extern const void* const IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

Creator* BSTDerivedCreator_scalar_deleting_dtor_GunDownStateChangeHandler(Creator* creator, uint32_t deletionFlags)
{
    creator->vtable = IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_GunDownStateChangeHandler

// @f4 0x140f83030
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_HeadTrackingOffHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_HeadTrackingOffHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_HeadTrackingOffHandler

// @f4 0x140f83080
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_HeadTrackingOnHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_HeadTrackingOnHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_HeadTrackingOnHandler

// @f4 0x140f830d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_HeadTrackingRotationOffHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<HeadTrackingRotationOffHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_HeadTrackingRotationOffHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_HeadTrackingRotationOffHandler

// @f4 0x140f83120
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_HeadTrackingRotationOnHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_HeadTrackingRotationOnHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_HeadTrackingRotationOnHandler

// @f4 0x140f83170
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_HitFrameHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_HitFrameHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_HitFrameHandler

// @f4 0x140f831c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_HolotapeLoadedHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_HolotapeLoadedHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_HolotapeLoadedHandler

// @f4 0x140f83210
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_IdleDialogueEnterHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_IdleDialogueEnterHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_IdleDialogueEnterHandler

// @f4 0x140f83260
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_IdleDialogueExitHandler {

struct FactoryCreator
{
    const void* dispatch;

    FactoryCreator* BSTDerivedCreator_scalar_deleting_dtor_IdleDialogueExitHandler(uint32_t flags);
};

extern const void* IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

FactoryCreator* FactoryCreator::BSTDerivedCreator_scalar_deleting_dtor_IdleDialogueExitHandler(uint32_t flags)
{
    dispatch = IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_IdleDialogueExitHandler

// @f4 0x140f832b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_IdleFlavorHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_IdleFlavorHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_IdleFlavorHandler

// @f4 0x140f83300
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_InterruptCastHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_InterruptCastHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_InterruptCastHandler

// @f4 0x140f83350
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_JumpAnimEventHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_JumpAnimEventHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_JumpAnimEventHandler

// @f4 0x140f833a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_KillActorHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_KillActorHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_KillActorHandler

// @f4 0x140f833f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_KillMoveEndHandler {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}


// Animation-event handler interface.
template <class Owner, class Key>
class IHandlerFunctor;

// Factory interface that creates objects of a base type.  src: RTTI
template <class Base>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Base* Create() = 0;
};

// Creator of the kill-move end handler (BSTDerivedCreator, RTTI).
class KillMoveEndHandlerCreator : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >
{
public:
    IHandlerFunctor<Actor, BSFixedString>* Create();

    KillMoveEndHandlerCreator* BSTDerivedCreator_scalar_deleting_dtor_KillMoveEndHandler(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
KillMoveEndHandlerCreator* KillMoveEndHandlerCreator::BSTDerivedCreator_scalar_deleting_dtor_KillMoveEndHandler(uint32_t flags)
{
    this->IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_KillMoveEndHandler

// @f4 0x140f83440
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_KillMoveStartHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_KillMoveStartHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_KillMoveStartHandler

// @f4 0x140f83490
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_KnockdownHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_KnockdownHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_KnockdownHandler

// @f4 0x140f834e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_KnockdownTargetHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_KnockdownTargetHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_KnockdownTargetHandler

// @f4 0x140f83530
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_LeftHandSpellCastHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_LeftHandSpellCastHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_LeftHandSpellCastHandler

// @f4 0x140f83580
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_LeftHandSpellFireHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_LeftHandSpellFireHandler_IHandlerFunctor_Actor_BSFixedString_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* object, uint32_t flags)
{
    object->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_LeftHandSpellFireHandler

// @f4 0x140f835d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_LoopingActivateHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_LoopingActivateHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_LoopingActivateHandler

// @f4 0x140f83620
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MotionDrivenHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_MotionDrivenHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MotionDrivenHandler

// @f4 0x140f83670
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MountDismountEndHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_MountDismountEndHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MountDismountEndHandler

// @f4 0x140f836c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_NPCAttachHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<NPCAttachHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_NPCAttachHandler_IHandlerFunctor_Actor_BSFixedString_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* object, uint32_t flags)
{
    object->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_NPCAttachHandler

// @f4 0x140f83710
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_NPCDetachHandler {
template <class T0, class T1> class IHandlerFunctor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* BSTDerivedCreator_NPCDetachHandler_ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_NPCDetachHandler

// @f4 0x140f83760
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PairedAttackDialogueHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PairedAttackDialogueHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPairedAttackDialogueHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PairedAttackDialogueHandler

// @f4 0x140f837b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PairedStopHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PairedStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPairedStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PairedStopHandler

// @f4 0x140f83800
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PerformActivationHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PerformActivationHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPerformActivationHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PerformActivationHandler

// @f4 0x140f83850
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PickNewIdleHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PickNewIdleHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPickNewIdleHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PickNewIdleHandler

// @f4 0x140f838a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PipboyBootSequenceHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PipboyBootSequenceHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPipboyBootSequenceHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PipboyBootSequenceHandler

// @f4 0x140f838f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PitchOverrideEndHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PitchOverrideEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPitchOverrideEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PitchOverrideEndHandler

// @f4 0x140f83940
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PitchOverrideStartHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PitchOverrideStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPitchOverrideStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PitchOverrideStartHandler

// @f4 0x140f83990
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PlayerBedEnterHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerBedEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerBedEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PlayerBedEnterHandler

// @f4 0x140f839e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PlayerChairEnterHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerChairEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerChairEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PlayerChairEnterHandler

// @f4 0x140f83a30
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PlayerFastEquipSoundHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerFastEquipSoundHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerFastEquipSoundHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PlayerFastEquipSoundHandler

// @f4 0x140f83a80
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PlayerFurnitureExitHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerFurnitureExitHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerFurnitureExitHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PlayerFurnitureExitHandler

// @f4 0x140f83ad0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PlayerSightedStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerSightedStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerSightedStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PlayerSightedStateChangeHandler

// @f4 0x140f83b20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PlayerSneakStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerSneakStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerSneakStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PlayerSneakStateChangeHandler

// @f4 0x140f83b70
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PlayerTerminalEnterHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerTerminalEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerTerminalEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PlayerTerminalEnterHandler

// @f4 0x140f83bc0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_RagdollAndGetUpHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RagdollAndGetUpHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VRagdollAndGetUpHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_RagdollAndGetUpHandler

// @f4 0x140f83c10
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_RagdollStartHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RagdollStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VRagdollStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_RagdollStartHandler

// @f4 0x140f83c60
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_ReadyStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReadyStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VReadyStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_ReadyStateChangeHandler

// @f4 0x140f83cb0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_RecoilStopHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RecoilStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VRecoilStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_RecoilStopHandler

// @f4 0x140f83d00
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_ReevaluateGraphStateHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReevaluateGraphStateHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VReevaluateGraphStateHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_ReevaluateGraphStateHandler

// @f4 0x140f83d50
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_RelaxedStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RelaxedStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VRelaxedStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_RelaxedStateChangeHandler

// @f4 0x140f83da0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_ReloadCompleteHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReloadCompleteHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VReloadCompleteHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_ReloadCompleteHandler

// @f4 0x140f83df0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_ReloadStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReloadStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VReloadStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_ReloadStateChangeHandler

// @f4 0x140f83e40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_RemoveRagdollHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RemoveRagdollHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VRemoveRagdollHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_RemoveRagdollHandler

// @f4 0x140f83e90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_RightHandSpellCastHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RightHandSpellCastHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VRightHandSpellCastHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_RightHandSpellCastHandler

// @f4 0x140f83ee0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_RightHandSpellFireHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RightHandSpellFireHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VRightHandSpellFireHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_RightHandSpellFireHandler

// @f4 0x140f83f30
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_SandManKillHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SandManKillHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VSandManKillHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_SandManKillHandler

// @f4 0x140f83f80
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_SightedStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SightedStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VSightedStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_SightedStateChangeHandler

// @f4 0x140f83fd0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_SneakStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SneakStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VSneakStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_SneakStateChangeHandler

// @f4 0x140f84020
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_StaggeredStopHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StaggeredStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VStaggeredStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_StaggeredStopHandler

// @f4 0x140f84070
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_StartFloatingHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StartFloatingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VStartFloatingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<StartFloatingHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<StartFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<StartFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<StartFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_StartFloatingHandler

// @f4 0x140f840c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_StartPCapVoiceHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StartPCapVoiceHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VStartPCapVoiceHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_StartPCapVoiceHandler

// @f4 0x140f84110
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_StopFloatingHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StopFloatingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VStopFloatingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_StopFloatingHandler

// @f4 0x140f84160
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_StopMountCameraHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StopMountCameraHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VStopMountCameraHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_StopMountCameraHandler

// @f4 0x140f841b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_SyncDeferDeathHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SyncDeferDeathHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VSyncDeferDeathHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_SyncDeferDeathHandler

// @f4 0x140f84200
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_SyncEarlyExitHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SyncEarlyExitHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VSyncEarlyExitHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<SyncEarlyExitHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<SyncEarlyExitHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<SyncEarlyExitHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<SyncEarlyExitHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_SyncEarlyExitHandler

// @f4 0x140f84250
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_UncullBoneHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UncullBoneHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VUncullBoneHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_UncullBoneHandler

// @f4 0x140f842a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_UncullFurnitureBoneHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UncullFurnitureBoneHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VUncullFurnitureBoneHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<UncullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<UncullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<UncullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<UncullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_UncullFurnitureBoneHandler

// @f4 0x140f842f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_UncullWeaponsHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UncullWeaponsHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VUncullWeaponsHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_UncullWeaponsHandler

// @f4 0x140f84340
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_UpdateSightedHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UpdateSightedHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VUpdateSightedHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<UpdateSightedHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<UpdateSightedHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<UpdateSightedHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<UpdateSightedHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_UpdateSightedHandler

// @f4 0x140f84390
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_UseStealthBoyHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UseStealthBoyHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VUseStealthBoyHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_UseStealthBoyHandler

// @f4 0x140f843e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_UseStimpakHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UseStimpakHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VUseStimpakHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_UseStimpakHandler

// @f4 0x140f84430
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_VoiceSpellCastHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class VoiceSpellCastHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VVoiceSpellCastHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_VoiceSpellCastHandler

// @f4 0x140f84480
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_VoiceSpellFireHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class VoiceSpellFireHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VVoiceSpellFireHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_VoiceSpellFireHandler

// @f4 0x140f844d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponAttachHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponAttachHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponAttachHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponAttachHandler

// @f4 0x140f84520
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponBeginDrawHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponBeginDrawHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponBeginDrawHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponBeginDrawHandler

// @f4 0x140f84570
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponBeginSheatheHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponBeginSheatheHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponBeginSheatheHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponBeginSheatheHandler

// @f4 0x140f845c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponDetachHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponDetachHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponDetachHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponDetachHandler

// @f4 0x140f84610
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponDrawHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponDrawHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponDrawHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponDrawHandler

// @f4 0x140f84660
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponFireHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponFireHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponFireHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponFireHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<WeaponFireHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<WeaponFireHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<WeaponFireHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponFireHandler

// @f4 0x140f846b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponSheatheHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponSheatheHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponSheatheHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponSheatheHandler

// @f4 0x140f84700
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponSwingHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponSwingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponSwingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponSwingHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<WeaponSwingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<WeaponSwingHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<WeaponSwingHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_WeaponSwingHandler

// @f4 0x140f84750
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_ZeroPitchHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ZeroPitchHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VZeroPitchHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_ZeroPitchHandler

// @f4 0x140f847a0
namespace ns_IBSTCreator_IHandlerFunctor_Actor_BSFixedString_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (slot 0 of IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>* object, unsigned int flags)
{
    object->IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IBSTCreator_IHandlerFunctor_Actor_BSFixedString_scalar_deleting_dtor

// @f4 0x140f847f0
namespace ns_IHandlerFunctor_Actor_BSFixedString_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 0 of IHandlerFunctor<Actor, BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IHandlerFunctor<Actor, BSFixedString>* object, unsigned int flags)
{
    object->IHandlerFunctor<Actor, BSFixedString>::~IHandlerFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IHandlerFunctor_Actor_BSFixedString_scalar_deleting_dtor

// @f4 0x140f84840
namespace ns_ActionActivateDoneHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVActionActivateDoneHandler@@)
class ActionActivateDoneHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ActionActivateDoneHandler() {}
};

// src: RTTI (slot 0 of ActionActivateDoneHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActionActivateDoneHandler* object, unsigned int flags)
{
    object->ActionActivateDoneHandler::~ActionActivateDoneHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ActionActivateDoneHandler_scalar_deleting_dtor

// @f4 0x140f84890
namespace ns_AddRagdollHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAddRagdollHandler@@)
class AddRagdollHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AddRagdollHandler() {}
};

// src: RTTI (slot 0 of AddRagdollHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AddRagdollHandler* object, unsigned int flags)
{
    object->AddRagdollHandler::~AddRagdollHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AddRagdollHandler_scalar_deleting_dtor

// @f4 0x140f848e0
namespace ns_AlertStateChangeHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAlertStateChangeHandler@@)
class AlertStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AlertStateChangeHandler() {}
};

// src: RTTI (slot 0 of AlertStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AlertStateChangeHandler* object, unsigned int flags)
{
    object->AlertStateChangeHandler::~AlertStateChangeHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AlertStateChangeHandler_scalar_deleting_dtor

// @f4 0x140f84930
namespace ns_AllowRotationHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAllowRotationHandler@@)
class AllowRotationHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AllowRotationHandler() {}
};

// src: RTTI (slot 0 of AllowRotationHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AllowRotationHandler* object, unsigned int flags)
{
    object->AllowRotationHandler::~AllowRotationHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AllowRotationHandler_scalar_deleting_dtor

// @f4 0x140f84980
namespace ns_AnimatedCameraDeltaStartHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAnimatedCameraDeltaStartHandler@@)
class AnimatedCameraDeltaStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AnimatedCameraDeltaStartHandler() {}
};

// src: RTTI (slot 0 of AnimatedCameraDeltaStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AnimatedCameraDeltaStartHandler* object, unsigned int flags)
{
    object->AnimatedCameraDeltaStartHandler::~AnimatedCameraDeltaStartHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AnimatedCameraDeltaStartHandler_scalar_deleting_dtor

// @f4 0x140f849d0
namespace ns_AnimatedCameraEndHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAnimatedCameraEndHandler@@)
class AnimatedCameraEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AnimatedCameraEndHandler() {}
};

// src: RTTI (slot 0 of AnimatedCameraEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AnimatedCameraEndHandler* object, unsigned int flags)
{
    object->AnimatedCameraEndHandler::~AnimatedCameraEndHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AnimatedCameraEndHandler_scalar_deleting_dtor

// @f4 0x140f84a20
namespace ns_AnimatedCameraStartHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAnimatedCameraStartHandler@@)
class AnimatedCameraStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AnimatedCameraStartHandler() {}
};

// src: RTTI (slot 0 of AnimatedCameraStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AnimatedCameraStartHandler* object, unsigned int flags)
{
    object->AnimatedCameraStartHandler::~AnimatedCameraStartHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AnimatedCameraStartHandler_scalar_deleting_dtor

// @f4 0x140f84a70
namespace ns_AnimationDrivenHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAnimationDrivenHandler@@)
class AnimationDrivenHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AnimationDrivenHandler() {}
};

// src: RTTI (slot 0 of AnimationDrivenHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AnimationDrivenHandler* object, unsigned int flags)
{
    object->AnimationDrivenHandler::~AnimationDrivenHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AnimationDrivenHandler_scalar_deleting_dtor

// @f4 0x140f84ac0
namespace ns_AnimationObjectDrawHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAnimationObjectDrawHandler@@)
class AnimationObjectDrawHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AnimationObjectDrawHandler() {}
};

// src: RTTI (slot 0 of AnimationObjectDrawHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AnimationObjectDrawHandler* object, unsigned int flags)
{
    object->AnimationObjectDrawHandler::~AnimationObjectDrawHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AnimationObjectDrawHandler_scalar_deleting_dtor

// @f4 0x140f84b10
namespace ns_AnimationObjectLoadHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAnimationObjectLoadHandler@@)
class AnimationObjectLoadHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AnimationObjectLoadHandler() {}
};

// src: RTTI (slot 0 of AnimationObjectLoadHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AnimationObjectLoadHandler* object, unsigned int flags)
{
    object->AnimationObjectLoadHandler::~AnimationObjectLoadHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AnimationObjectLoadHandler_scalar_deleting_dtor

// @f4 0x140f84b60
namespace ns_AnticipateAttackHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAnticipateAttackHandler@@)
class AnticipateAttackHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AnticipateAttackHandler() {}
};

// src: RTTI (slot 0 of AnticipateAttackHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AnticipateAttackHandler* object, unsigned int flags)
{
    object->AnticipateAttackHandler::~AnticipateAttackHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AnticipateAttackHandler_scalar_deleting_dtor

// @f4 0x140f84bb0
namespace ns_ArrowAttachHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVArrowAttachHandler@@)
class ArrowAttachHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ArrowAttachHandler() {}
};

// src: RTTI (slot 0 of ArrowAttachHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ArrowAttachHandler* object, unsigned int flags)
{
    object->ArrowAttachHandler::~ArrowAttachHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ArrowAttachHandler_scalar_deleting_dtor

// @f4 0x140f84c00
namespace ns_ArrowDetachHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVArrowDetachHandler@@)
class ArrowDetachHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ArrowDetachHandler() {}
};

// src: RTTI (slot 0 of ArrowDetachHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ArrowDetachHandler* object, unsigned int flags)
{
    object->ArrowDetachHandler::~ArrowDetachHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ArrowDetachHandler_scalar_deleting_dtor

// @f4 0x140f84c50
namespace ns_AttachReferenceHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAttachReferenceHandler@@)
class AttachReferenceHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AttachReferenceHandler() {}
};

// src: RTTI (slot 0 of AttachReferenceHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AttachReferenceHandler* object, unsigned int flags)
{
    object->AttachReferenceHandler::~AttachReferenceHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AttachReferenceHandler_scalar_deleting_dtor

// @f4 0x140f84ca0
namespace ns_AttackStateChangeHandler0_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAttackStateChangeHandler@@)
class AttackStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AttackStateChangeHandler() {}
};

// src: RTTI (.?AVAttackStateChangeHandler0@@)
class AttackStateChangeHandler0 : public AttackStateChangeHandler {
public:
    virtual ~AttackStateChangeHandler0() {}
};

// src: RTTI (slot 0 of AttackStateChangeHandler0's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AttackStateChangeHandler0* object, unsigned int flags)
{
    object->AttackStateChangeHandler0::~AttackStateChangeHandler0();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AttackStateChangeHandler0_scalar_deleting_dtor

// @f4 0x140f84cf0
namespace ns_AttackStateChangeHandler1_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAttackStateChangeHandler@@)
class AttackStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AttackStateChangeHandler() {}
};

// src: RTTI (.?AVAttackStateChangeHandler1@@)
class AttackStateChangeHandler1 : public AttackStateChangeHandler {
public:
    virtual ~AttackStateChangeHandler1() {}
};

// src: RTTI (slot 0 of AttackStateChangeHandler1's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AttackStateChangeHandler1* object, unsigned int flags)
{
    object->AttackStateChangeHandler1::~AttackStateChangeHandler1();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AttackStateChangeHandler1_scalar_deleting_dtor

// @f4 0x140f84d40
namespace ns_AttackStateChangeHandler2_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAttackStateChangeHandler@@)
class AttackStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AttackStateChangeHandler() {}
};

// src: RTTI (.?AVAttackStateChangeHandler2@@)
class AttackStateChangeHandler2 : public AttackStateChangeHandler {
public:
    virtual ~AttackStateChangeHandler2() {}
};

// src: RTTI (slot 0 of AttackStateChangeHandler2's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AttackStateChangeHandler2* object, unsigned int flags)
{
    object->AttackStateChangeHandler2::~AttackStateChangeHandler2();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AttackStateChangeHandler2_scalar_deleting_dtor

// @f4 0x140f84d90
namespace ns_AttackStateChangeHandler3_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAttackStateChangeHandler@@)
class AttackStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AttackStateChangeHandler() {}
};

// src: RTTI (.?AVAttackStateChangeHandler3@@)
class AttackStateChangeHandler3 : public AttackStateChangeHandler {
public:
    virtual ~AttackStateChangeHandler3() {}
};

// src: RTTI (slot 0 of AttackStateChangeHandler3's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AttackStateChangeHandler3* object, unsigned int flags)
{
    object->AttackStateChangeHandler3::~AttackStateChangeHandler3();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AttackStateChangeHandler3_scalar_deleting_dtor

// @f4 0x140f84de0
namespace ns_AttackStateChangeHandler4_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAttackStateChangeHandler@@)
class AttackStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AttackStateChangeHandler() {}
};

// src: RTTI (.?AVAttackStateChangeHandler4@@)
class AttackStateChangeHandler4 : public AttackStateChangeHandler {
public:
    virtual ~AttackStateChangeHandler4() {}
};

// src: RTTI (slot 0 of AttackStateChangeHandler4's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AttackStateChangeHandler4* object, unsigned int flags)
{
    object->AttackStateChangeHandler4::~AttackStateChangeHandler4();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AttackStateChangeHandler4_scalar_deleting_dtor

// @f4 0x140f84e30
namespace ns_AttackStateChangeHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAttackStateChangeHandler@@)
class AttackStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AttackStateChangeHandler() {}
};

// src: RTTI (slot 0 of AttackStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AttackStateChangeHandler* object, unsigned int flags)
{
    object->AttackStateChangeHandler::~AttackStateChangeHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AttackStateChangeHandler_scalar_deleting_dtor

// @f4 0x140f84e80
namespace ns_AttackStopHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAttackStopHandler@@)
class AttackStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AttackStopHandler() {}
};

// src: RTTI (slot 0 of AttackStopHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AttackStopHandler* object, unsigned int flags)
{
    object->AttackStopHandler::~AttackStopHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AttackStopHandler_scalar_deleting_dtor

// @f4 0x140f84ed0
namespace ns_AttackWinEndHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAttackWinEndHandler@@)
class AttackWinEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AttackWinEndHandler() {}
};

// src: RTTI (slot 0 of AttackWinEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AttackWinEndHandler* object, unsigned int flags)
{
    object->AttackWinEndHandler::~AttackWinEndHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AttackWinEndHandler_scalar_deleting_dtor

// @f4 0x140f84f20
namespace ns_AttackWinStartHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAttackWinStartHandler@@)
class AttackWinStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AttackWinStartHandler() {}
};

// src: RTTI (slot 0 of AttackWinStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AttackWinStartHandler* object, unsigned int flags)
{
    object->AttackWinStartHandler::~AttackWinStartHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AttackWinStartHandler_scalar_deleting_dtor

// @f4 0x140f84f70
namespace ns_AwakeSoundFadeHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAwakeSoundFadeHandler@@)
class AwakeSoundFadeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AwakeSoundFadeHandler() {}
};

// src: RTTI (slot 0 of AwakeSoundFadeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AwakeSoundFadeHandler* object, unsigned int flags)
{
    object->AwakeSoundFadeHandler::~AwakeSoundFadeHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AwakeSoundFadeHandler_scalar_deleting_dtor

// @f4 0x140f84fc0
namespace ns_AwakeSoundPauseHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAwakeSoundPauseHandler@@)
class AwakeSoundPauseHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AwakeSoundPauseHandler() {}
};

// src: RTTI (slot 0 of AwakeSoundPauseHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AwakeSoundPauseHandler* object, unsigned int flags)
{
    object->AwakeSoundPauseHandler::~AwakeSoundPauseHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AwakeSoundPauseHandler_scalar_deleting_dtor

// @f4 0x140f85010
namespace ns_AwakeSoundResumeHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAwakeSoundResumeHandler@@)
class AwakeSoundResumeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AwakeSoundResumeHandler() {}
};

// src: RTTI (slot 0 of AwakeSoundResumeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AwakeSoundResumeHandler* object, unsigned int flags)
{
    object->AwakeSoundResumeHandler::~AwakeSoundResumeHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AwakeSoundResumeHandler_scalar_deleting_dtor

// @f4 0x140f85060
namespace ns_AwakeSoundStopHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVAwakeSoundStopHandler@@)
class AwakeSoundStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AwakeSoundStopHandler() {}
};

// src: RTTI (slot 0 of AwakeSoundStopHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AwakeSoundStopHandler* object, unsigned int flags)
{
    object->AwakeSoundStopHandler::~AwakeSoundStopHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AwakeSoundStopHandler_scalar_deleting_dtor

// @f4 0x140f850b0
namespace ns_BedEnterHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVBedEnterHandler@@)
class BedEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~BedEnterHandler() {}
};

// src: RTTI (slot 0 of BedEnterHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BedEnterHandler* object, unsigned int flags)
{
    object->BedEnterHandler::~BedEnterHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BedEnterHandler_scalar_deleting_dtor

// @f4 0x140f85100
namespace ns_BedFurnitureExitHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVBedFurnitureExitHandler@@)
class BedFurnitureExitHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~BedFurnitureExitHandler() {}
};

// src: RTTI (slot 0 of BedFurnitureExitHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BedFurnitureExitHandler* object, unsigned int flags)
{
    object->BedFurnitureExitHandler::~BedFurnitureExitHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BedFurnitureExitHandler_scalar_deleting_dtor

// @f4 0x140f85150
namespace ns_BowDrawnHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVBowDrawnHandler@@)
class BowDrawnHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~BowDrawnHandler() {}
};

// src: RTTI (slot 0 of BowDrawnHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BowDrawnHandler* object, unsigned int flags)
{
    object->BowDrawnHandler::~BowDrawnHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BowDrawnHandler_scalar_deleting_dtor

// @f4 0x140f851a0
namespace ns_BowReleaseHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVBowReleaseHandler@@)
class BowReleaseHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~BowReleaseHandler() {}
};

// src: RTTI (slot 0 of BowReleaseHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BowReleaseHandler* object, unsigned int flags)
{
    object->BowReleaseHandler::~BowReleaseHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BowReleaseHandler_scalar_deleting_dtor

// @f4 0x140f851f0
namespace ns_BowZoomStartHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVBowZoomStartHandler@@)
class BowZoomStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~BowZoomStartHandler() {}
};

// src: RTTI (slot 0 of BowZoomStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BowZoomStartHandler* object, unsigned int flags)
{
    object->BowZoomStartHandler::~BowZoomStartHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BowZoomStartHandler_scalar_deleting_dtor

// @f4 0x140f85240
namespace ns_BowZoomStopHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVBowZoomStopHandler@@)
class BowZoomStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~BowZoomStopHandler() {}
};

// src: RTTI (slot 0 of BowZoomStopHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BowZoomStopHandler* object, unsigned int flags)
{
    object->BowZoomStopHandler::~BowZoomStopHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BowZoomStopHandler_scalar_deleting_dtor

// @f4 0x140f85290
namespace ns_CameraOverrideStartHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVCameraOverrideStartHandler@@)
class CameraOverrideStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~CameraOverrideStartHandler() {}
};

// src: RTTI (slot 0 of CameraOverrideStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CameraOverrideStartHandler* object, unsigned int flags)
{
    object->CameraOverrideStartHandler::~CameraOverrideStartHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CameraOverrideStartHandler_scalar_deleting_dtor

// @f4 0x140f852e0
namespace ns_CameraOverrideStopHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVCameraOverrideStopHandler@@)
class CameraOverrideStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~CameraOverrideStopHandler() {}
};

// src: RTTI (slot 0 of CameraOverrideStopHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CameraOverrideStopHandler* object, unsigned int flags)
{
    object->CameraOverrideStopHandler::~CameraOverrideStopHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CameraOverrideStopHandler_scalar_deleting_dtor

// @f4 0x140f85330
namespace ns_CameraShakeHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVCameraShakeHandler@@)
class CameraShakeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~CameraShakeHandler() {}
};

// src: RTTI (slot 0 of CameraShakeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CameraShakeHandler* object, unsigned int flags)
{
    object->CameraShakeHandler::~CameraShakeHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CameraShakeHandler_scalar_deleting_dtor

// @f4 0x140f85380
namespace ns_ChairEnterHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVChairEnterHandler@@)
class ChairEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ChairEnterHandler() {}
};

// src: RTTI (slot 0 of ChairEnterHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ChairEnterHandler* object, unsigned int flags)
{
    object->ChairEnterHandler::~ChairEnterHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ChairEnterHandler_scalar_deleting_dtor

// @f4 0x140f853d0
namespace ns_ChairFurnitureExitHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVChairFurnitureExitHandler@@)
class ChairFurnitureExitHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ChairFurnitureExitHandler() {}
};

// src: RTTI (slot 0 of ChairFurnitureExitHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ChairFurnitureExitHandler* object, unsigned int flags)
{
    object->ChairFurnitureExitHandler::~ChairFurnitureExitHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ChairFurnitureExitHandler_scalar_deleting_dtor

// @f4 0x140f85420
namespace ns_CullFurnitureBoneHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVCullFurnitureBoneHandler@@)
class CullFurnitureBoneHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~CullFurnitureBoneHandler() {}
};

// src: RTTI (slot 0 of CullFurnitureBoneHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CullFurnitureBoneHandler* object, unsigned int flags)
{
    object->CullFurnitureBoneHandler::~CullFurnitureBoneHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CullFurnitureBoneHandler_scalar_deleting_dtor

// @f4 0x140f85470
namespace ns_CullWeaponsHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVCullWeaponsHandler@@)
class CullWeaponsHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~CullWeaponsHandler() {}
};

// src: RTTI (slot 0 of CullWeaponsHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CullWeaponsHandler* object, unsigned int flags)
{
    object->CullWeaponsHandler::~CullWeaponsHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CullWeaponsHandler_scalar_deleting_dtor

// @f4 0x140f854c0
namespace ns_DeathEmoteHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVDeathEmoteHandler@@)
class DeathEmoteHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~DeathEmoteHandler() {}
};

// src: RTTI (slot 0 of DeathEmoteHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DeathEmoteHandler* object, unsigned int flags)
{
    object->DeathEmoteHandler::~DeathEmoteHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DeathEmoteHandler_scalar_deleting_dtor

// @f4 0x140f85510
namespace ns_DeathStopHandler_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class Actor;
class BSFixedString;

template<class Receiver, class Event>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor() throw() {}
    IHandlerFunctor* DeathStopHandler_scalar_deleting_dtor(uint32_t flags);
};

template<>
IHandlerFunctor<Actor, BSFixedString>*
IHandlerFunctor<Actor, BSFixedString>::DeathStopHandler_scalar_deleting_dtor(uint32_t flags)
{
    this->IHandlerFunctor::~IHandlerFunctor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_DeathStopHandler_scalar_deleting_dtor

// @f4 0x140f85560
namespace ns_DesyncInteractionHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVDesyncInteractionHandler@@)
class DesyncInteractionHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~DesyncInteractionHandler() {}
};

// src: RTTI (slot 0 of DesyncInteractionHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DesyncInteractionHandler* object, unsigned int flags)
{
    object->DesyncInteractionHandler::~DesyncInteractionHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DesyncInteractionHandler_scalar_deleting_dtor

// @f4 0x140f855b0
namespace ns_DisableCharacterBumperHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVDisableCharacterBumperHandler@@)
class DisableCharacterBumperHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~DisableCharacterBumperHandler() {}
};

// src: RTTI (slot 0 of DisableCharacterBumperHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DisableCharacterBumperHandler* object, unsigned int flags)
{
    object->DisableCharacterBumperHandler::~DisableCharacterBumperHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DisableCharacterBumperHandler_scalar_deleting_dtor

// @f4 0x140f85600
namespace ns_DisableCharacterPitchHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVDisableCharacterPitchHandler@@)
class DisableCharacterPitchHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~DisableCharacterPitchHandler() {}
};

// src: RTTI (slot 0 of DisableCharacterPitchHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DisableCharacterPitchHandler* object, unsigned int flags)
{
    object->DisableCharacterPitchHandler::~DisableCharacterPitchHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DisableCharacterPitchHandler_scalar_deleting_dtor

// @f4 0x140f85650
namespace ns_DisableCollisionHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVDisableCollisionHandler@@)
class DisableCollisionHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~DisableCollisionHandler() {}
};

// src: RTTI (slot 0 of DisableCollisionHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DisableCollisionHandler* object, unsigned int flags)
{
    object->DisableCollisionHandler::~DisableCollisionHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DisableCollisionHandler_scalar_deleting_dtor

// @f4 0x140f856a0
namespace ns_DoNotInterruptAnimationHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVDoNotInterruptAnimationHandler@@)
class DoNotInterruptAnimationHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~DoNotInterruptAnimationHandler() {}
};

// src: RTTI (slot 0 of DoNotInterruptAnimationHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DoNotInterruptAnimationHandler* object, unsigned int flags)
{
    object->DoNotInterruptAnimationHandler::~DoNotInterruptAnimationHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DoNotInterruptAnimationHandler_scalar_deleting_dtor

// @f4 0x140f856f0
namespace ns_EjectShellCasingHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVEjectShellCasingHandler@@)
class EjectShellCasingHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~EjectShellCasingHandler() {}
};

// src: RTTI (slot 0 of EjectShellCasingHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EjectShellCasingHandler* object, unsigned int flags)
{
    object->EjectShellCasingHandler::~EjectShellCasingHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_EjectShellCasingHandler_scalar_deleting_dtor

// @f4 0x140f85740
namespace ns_EnableCharacterBumperHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVEnableCharacterBumperHandler@@)
class EnableCharacterBumperHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~EnableCharacterBumperHandler() {}
};

// src: RTTI (slot 0 of EnableCharacterBumperHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EnableCharacterBumperHandler* object, unsigned int flags)
{
    object->EnableCharacterBumperHandler::~EnableCharacterBumperHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_EnableCharacterBumperHandler_scalar_deleting_dtor

// @f4 0x140f85790
namespace ns_EnableCharacterPitchHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVEnableCharacterPitchHandler@@)
class EnableCharacterPitchHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~EnableCharacterPitchHandler() {}
};

// src: RTTI (slot 0 of EnableCharacterPitchHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EnableCharacterPitchHandler* object, unsigned int flags)
{
    object->EnableCharacterPitchHandler::~EnableCharacterPitchHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_EnableCharacterPitchHandler_scalar_deleting_dtor

// @f4 0x140f857e0
namespace ns_EnableCollisionHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVEnableCollisionHandler@@)
class EnableCollisionHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~EnableCollisionHandler() {}
};

// src: RTTI (slot 0 of EnableCollisionHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EnableCollisionHandler* object, unsigned int flags)
{
    object->EnableCollisionHandler::~EnableCollisionHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_EnableCollisionHandler_scalar_deleting_dtor

// @f4 0x140f85830
namespace ns_EndSummonAnimationHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVEndSummonAnimationHandler@@)
class EndSummonAnimationHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~EndSummonAnimationHandler() {}
};

// src: RTTI (slot 0 of EndSummonAnimationHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EndSummonAnimationHandler* object, unsigned int flags)
{
    object->EndSummonAnimationHandler::~EndSummonAnimationHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_EndSummonAnimationHandler_scalar_deleting_dtor

// @f4 0x140f85880
namespace ns_FaceEmotionalIdleHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVFaceEmotionalIdleHandler@@)
class FaceEmotionalIdleHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FaceEmotionalIdleHandler() {}
};

// src: RTTI (slot 0 of FaceEmotionalIdleHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FaceEmotionalIdleHandler* object, unsigned int flags)
{
    object->FaceEmotionalIdleHandler::~FaceEmotionalIdleHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FaceEmotionalIdleHandler_scalar_deleting_dtor

// @f4 0x140f858d0
namespace ns_FlightActionEndHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVFlightActionEndHandler@@)
class FlightActionEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightActionEndHandler() {}
};

// src: RTTI (slot 0 of FlightActionEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightActionEndHandler* object, unsigned int flags)
{
    object->FlightActionEndHandler::~FlightActionEndHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlightActionEndHandler_scalar_deleting_dtor

// @f4 0x140f85920
namespace ns_FlightActionEntryEndHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVFlightActionEntryEndHandler@@)
class FlightActionEntryEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightActionEntryEndHandler() {}
};

// src: RTTI (slot 0 of FlightActionEntryEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightActionEntryEndHandler* object, unsigned int flags)
{
    object->FlightActionEntryEndHandler::~FlightActionEntryEndHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlightActionEntryEndHandler_scalar_deleting_dtor

// @f4 0x140f85970
namespace ns_FlightActionGrabHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVFlightActionGrabHandler@@)
class FlightActionGrabHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightActionGrabHandler() {}
};

// src: RTTI (slot 0 of FlightActionGrabHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightActionGrabHandler* object, unsigned int flags)
{
    object->FlightActionGrabHandler::~FlightActionGrabHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlightActionGrabHandler_scalar_deleting_dtor

// @f4 0x140f859c0
namespace ns_FlightActionHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVFlightActionHandler@@)
class FlightActionHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightActionHandler() {}
};

// src: RTTI (slot 0 of FlightActionHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightActionHandler* object, unsigned int flags)
{
    object->FlightActionHandler::~FlightActionHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlightActionHandler_scalar_deleting_dtor

// @f4 0x140f85a10
namespace ns_FlightActionReleaseHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVFlightActionReleaseHandler@@)
class FlightActionReleaseHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightActionReleaseHandler() {}
};

// src: RTTI (slot 0 of FlightActionReleaseHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightActionReleaseHandler* object, unsigned int flags)
{
    object->FlightActionReleaseHandler::~FlightActionReleaseHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlightActionReleaseHandler_scalar_deleting_dtor

// @f4 0x140f85a60
namespace ns_FlightCrashLandStartHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVFlightCrashLandStartHandler@@)
class FlightCrashLandStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightCrashLandStartHandler() {}
};

// src: RTTI (slot 0 of FlightCrashLandStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightCrashLandStartHandler* object, unsigned int flags)
{
    object->FlightCrashLandStartHandler::~FlightCrashLandStartHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlightCrashLandStartHandler_scalar_deleting_dtor

// @f4 0x140f85ab0
namespace ns_FlightCruisingHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVFlightCruisingHandler@@)
class FlightCruisingHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightCruisingHandler() {}
};

// src: RTTI (slot 0 of FlightCruisingHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightCruisingHandler* object, unsigned int flags)
{
    object->FlightCruisingHandler::~FlightCruisingHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlightCruisingHandler_scalar_deleting_dtor

// @f4 0x140f85b00
namespace ns_FlightHoveringHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVFlightHoveringHandler@@)
class FlightHoveringHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightHoveringHandler() {}
};

// src: RTTI (slot 0 of FlightHoveringHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightHoveringHandler* object, unsigned int flags)
{
    object->FlightHoveringHandler::~FlightHoveringHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlightHoveringHandler_scalar_deleting_dtor

// @f4 0x140f85b50
namespace ns_FlightLandEndHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVFlightLandEndHandler@@)
class FlightLandEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightLandEndHandler() {}
};

// src: RTTI (slot 0 of FlightLandEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightLandEndHandler* object, unsigned int flags)
{
    object->FlightLandEndHandler::~FlightLandEndHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlightLandEndHandler_scalar_deleting_dtor

// @f4 0x140f85ba0
namespace ns_FlightLandHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVFlightLandHandler@@)
class FlightLandHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightLandHandler() {}
};

// src: RTTI (slot 0 of FlightLandHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightLandHandler* object, unsigned int flags)
{
    object->FlightLandHandler::~FlightLandHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlightLandHandler_scalar_deleting_dtor

// @f4 0x140f85bf0
namespace ns_FlightLandingHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVFlightLandingHandler@@)
class FlightLandingHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightLandingHandler() {}
};

// src: RTTI (slot 0 of FlightLandingHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightLandingHandler* object, unsigned int flags)
{
    object->FlightLandingHandler::~FlightLandingHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlightLandingHandler_scalar_deleting_dtor

// @f4 0x140f85c40
namespace ns_FlightPerchingHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVFlightPerchingHandler@@)
class FlightPerchingHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightPerchingHandler() {}
};

// src: RTTI (slot 0 of FlightPerchingHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightPerchingHandler* object, unsigned int flags)
{
    object->FlightPerchingHandler::~FlightPerchingHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlightPerchingHandler_scalar_deleting_dtor

// @f4 0x140f85c90
namespace ns_FlightTakeOffHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVFlightTakeOffHandler@@)
class FlightTakeOffHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightTakeOffHandler() {}
};

// src: RTTI (slot 0 of FlightTakeOffHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightTakeOffHandler* object, unsigned int flags)
{
    object->FlightTakeOffHandler::~FlightTakeOffHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlightTakeOffHandler_scalar_deleting_dtor

// @f4 0x140f85ce0
namespace ns_GetUpEndHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVGetUpEndHandler@@)
class GetUpEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~GetUpEndHandler() {}
};

// src: RTTI (slot 0 of GetUpEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GetUpEndHandler* object, unsigned int flags)
{
    object->GetUpEndHandler::~GetUpEndHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_GetUpEndHandler_scalar_deleting_dtor

// @f4 0x140f85d30
namespace ns_GetUpStartHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVGetUpStartHandler@@)
class GetUpStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~GetUpStartHandler() {}
};

// src: RTTI (slot 0 of GetUpStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GetUpStartHandler* object, unsigned int flags)
{
    object->GetUpStartHandler::~GetUpStartHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_GetUpStartHandler_scalar_deleting_dtor

// @f4 0x140f85d80
namespace ns_GunDownStateChangeHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVGunDownStateChangeHandler@@)
class GunDownStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~GunDownStateChangeHandler() {}
};

// src: RTTI (slot 0 of GunDownStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GunDownStateChangeHandler* object, unsigned int flags)
{
    object->GunDownStateChangeHandler::~GunDownStateChangeHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_GunDownStateChangeHandler_scalar_deleting_dtor

// @f4 0x140f85dd0
namespace ns_HeadTrackingOffHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVHeadTrackingOffHandler@@)
class HeadTrackingOffHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~HeadTrackingOffHandler() {}
};

// src: RTTI (slot 0 of HeadTrackingOffHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HeadTrackingOffHandler* object, unsigned int flags)
{
    object->HeadTrackingOffHandler::~HeadTrackingOffHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HeadTrackingOffHandler_scalar_deleting_dtor

// @f4 0x140f85e20
namespace ns_HeadTrackingOnHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVHeadTrackingOnHandler@@)
class HeadTrackingOnHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~HeadTrackingOnHandler() {}
};

// src: RTTI (slot 0 of HeadTrackingOnHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HeadTrackingOnHandler* object, unsigned int flags)
{
    object->HeadTrackingOnHandler::~HeadTrackingOnHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HeadTrackingOnHandler_scalar_deleting_dtor

// @f4 0x140f85e70
namespace ns_HeadTrackingRotationOffHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVHeadTrackingRotationOffHandler@@)
class HeadTrackingRotationOffHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~HeadTrackingRotationOffHandler() {}
};

// src: RTTI (slot 0 of HeadTrackingRotationOffHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HeadTrackingRotationOffHandler* object, unsigned int flags)
{
    object->HeadTrackingRotationOffHandler::~HeadTrackingRotationOffHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HeadTrackingRotationOffHandler_scalar_deleting_dtor

// @f4 0x140f85ec0
namespace ns_HeadTrackingRotationOnHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVHeadTrackingRotationOnHandler@@)
class HeadTrackingRotationOnHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~HeadTrackingRotationOnHandler() {}
};

// src: RTTI (slot 0 of HeadTrackingRotationOnHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HeadTrackingRotationOnHandler* object, unsigned int flags)
{
    object->HeadTrackingRotationOnHandler::~HeadTrackingRotationOnHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HeadTrackingRotationOnHandler_scalar_deleting_dtor

// @f4 0x140f85f10
namespace ns_HitFrameHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVHitFrameHandler@@)
class HitFrameHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~HitFrameHandler() {}
};

// src: RTTI (slot 0 of HitFrameHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HitFrameHandler* object, unsigned int flags)
{
    object->HitFrameHandler::~HitFrameHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HitFrameHandler_scalar_deleting_dtor

// @f4 0x140f85f60
namespace ns_HolotapeLoadedHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVHolotapeLoadedHandler@@)
class HolotapeLoadedHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~HolotapeLoadedHandler() {}
};

// src: RTTI (slot 0 of HolotapeLoadedHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HolotapeLoadedHandler* object, unsigned int flags)
{
    object->HolotapeLoadedHandler::~HolotapeLoadedHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HolotapeLoadedHandler_scalar_deleting_dtor

// @f4 0x140f85fb0
namespace ns_IdleDialogueEnterHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVIdleDialogueEnterHandler@@)
class IdleDialogueEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~IdleDialogueEnterHandler() {}
};

// src: RTTI (slot 0 of IdleDialogueEnterHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IdleDialogueEnterHandler* object, unsigned int flags)
{
    object->IdleDialogueEnterHandler::~IdleDialogueEnterHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IdleDialogueEnterHandler_scalar_deleting_dtor

// @f4 0x140f86000
namespace ns_IdleDialogueExitHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVIdleDialogueExitHandler@@)
class IdleDialogueExitHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~IdleDialogueExitHandler() {}
};

// src: RTTI (slot 0 of IdleDialogueExitHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IdleDialogueExitHandler* object, unsigned int flags)
{
    object->IdleDialogueExitHandler::~IdleDialogueExitHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IdleDialogueExitHandler_scalar_deleting_dtor

// @f4 0x140f86050
namespace ns_IdleFlavorHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVIdleFlavorHandler@@)
class IdleFlavorHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~IdleFlavorHandler() {}
};

// src: RTTI (slot 0 of IdleFlavorHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IdleFlavorHandler* object, unsigned int flags)
{
    object->IdleFlavorHandler::~IdleFlavorHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IdleFlavorHandler_scalar_deleting_dtor

// @f4 0x140f860a0
namespace ns_InterruptCastHandler_scalar_deleting_dtor {
class Actor;
class BSFixedString;

template <class Receiver, class Event>
struct IHandlerFunctor
{
    virtual ~IHandlerFunctor() {}
    IHandlerFunctor* InterruptCastHandler_scalar_deleting_dtor(uint32_t flags);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template <>
IHandlerFunctor<Actor, BSFixedString>*
IHandlerFunctor<Actor, BSFixedString>::InterruptCastHandler_scalar_deleting_dtor(uint32_t flags)
{
    this->IHandlerFunctor::~IHandlerFunctor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_InterruptCastHandler_scalar_deleting_dtor

// @f4 0x140f860f0
namespace ns_JumpAnimEventHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVJumpAnimEventHandler@@)
class JumpAnimEventHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~JumpAnimEventHandler() {}
};

// src: RTTI (slot 0 of JumpAnimEventHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(JumpAnimEventHandler* object, unsigned int flags)
{
    object->JumpAnimEventHandler::~JumpAnimEventHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_JumpAnimEventHandler_scalar_deleting_dtor

// @f4 0x140f86140
namespace ns_KillActorHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVKillActorHandler@@)
class KillActorHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~KillActorHandler() {}
};

// src: RTTI (slot 0 of KillActorHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(KillActorHandler* object, unsigned int flags)
{
    object->KillActorHandler::~KillActorHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_KillActorHandler_scalar_deleting_dtor

// @f4 0x140f86190
namespace ns_KillMoveEndHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVKillMoveEndHandler@@)
class KillMoveEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~KillMoveEndHandler() {}
};

// src: RTTI (slot 0 of KillMoveEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(KillMoveEndHandler* object, unsigned int flags)
{
    object->KillMoveEndHandler::~KillMoveEndHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_KillMoveEndHandler_scalar_deleting_dtor

// @f4 0x140f861e0
namespace ns_KillMoveStartHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVKillMoveStartHandler@@)
class KillMoveStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~KillMoveStartHandler() {}
};

// src: RTTI (slot 0 of KillMoveStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(KillMoveStartHandler* object, unsigned int flags)
{
    object->KillMoveStartHandler::~KillMoveStartHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_KillMoveStartHandler_scalar_deleting_dtor

// @f4 0x140f86230
namespace ns_KnockdownHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVKnockdownHandler@@)
class KnockdownHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~KnockdownHandler() {}
};

// src: RTTI (slot 0 of KnockdownHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(KnockdownHandler* object, unsigned int flags)
{
    object->KnockdownHandler::~KnockdownHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_KnockdownHandler_scalar_deleting_dtor

// @f4 0x140f86280
namespace ns_KnockdownTargetHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVKnockdownTargetHandler@@)
class KnockdownTargetHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~KnockdownTargetHandler() {}
};

// src: RTTI (slot 0 of KnockdownTargetHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(KnockdownTargetHandler* object, unsigned int flags)
{
    object->KnockdownTargetHandler::~KnockdownTargetHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_KnockdownTargetHandler_scalar_deleting_dtor

// @f4 0x140f862d0
namespace ns_LeftHandSpellCastHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVLeftHandSpellCastHandler@@)
class LeftHandSpellCastHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~LeftHandSpellCastHandler() {}
};

// src: RTTI (slot 0 of LeftHandSpellCastHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LeftHandSpellCastHandler* object, unsigned int flags)
{
    object->LeftHandSpellCastHandler::~LeftHandSpellCastHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_LeftHandSpellCastHandler_scalar_deleting_dtor

// @f4 0x140f86320
namespace ns_LeftHandSpellFireHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVLeftHandSpellFireHandler@@)
class LeftHandSpellFireHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~LeftHandSpellFireHandler() {}
};

// src: RTTI (slot 0 of LeftHandSpellFireHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LeftHandSpellFireHandler* object, unsigned int flags)
{
    object->LeftHandSpellFireHandler::~LeftHandSpellFireHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_LeftHandSpellFireHandler_scalar_deleting_dtor

// @f4 0x140f86370
namespace ns_LoopingActivateHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVLoopingActivateHandler@@)
class LoopingActivateHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~LoopingActivateHandler() {}
};

// src: RTTI (slot 0 of LoopingActivateHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LoopingActivateHandler* object, unsigned int flags)
{
    object->LoopingActivateHandler::~LoopingActivateHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_LoopingActivateHandler_scalar_deleting_dtor

// @f4 0x140f863c0
namespace ns_MotionDrivenHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVMotionDrivenHandler@@)
class MotionDrivenHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~MotionDrivenHandler() {}
};

// src: RTTI (slot 0 of MotionDrivenHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MotionDrivenHandler* object, unsigned int flags)
{
    object->MotionDrivenHandler::~MotionDrivenHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_MotionDrivenHandler_scalar_deleting_dtor

// @f4 0x140f86410
namespace ns_MountDismountEndHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVMountDismountEndHandler@@)
class MountDismountEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~MountDismountEndHandler() {}
};

// src: RTTI (slot 0 of MountDismountEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MountDismountEndHandler* object, unsigned int flags)
{
    object->MountDismountEndHandler::~MountDismountEndHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_MountDismountEndHandler_scalar_deleting_dtor

// @f4 0x140f86460
namespace ns_NPCAttachHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVNPCAttachHandler@@)
class NPCAttachHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~NPCAttachHandler() {}
};

// src: RTTI (slot 0 of NPCAttachHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NPCAttachHandler* object, unsigned int flags)
{
    object->NPCAttachHandler::~NPCAttachHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NPCAttachHandler_scalar_deleting_dtor

// @f4 0x140f864b0
namespace ns_NPCDetachHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVNPCDetachHandler@@)
class NPCDetachHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~NPCDetachHandler() {}
};

// src: RTTI (slot 0 of NPCDetachHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NPCDetachHandler* object, unsigned int flags)
{
    object->NPCDetachHandler::~NPCDetachHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NPCDetachHandler_scalar_deleting_dtor

// @f4 0x140f86500
namespace ns_PairedAttackDialogueHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPairedAttackDialogueHandler@@)
class PairedAttackDialogueHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PairedAttackDialogueHandler() {}
};

// src: RTTI (slot 0 of PairedAttackDialogueHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PairedAttackDialogueHandler* object, unsigned int flags)
{
    object->PairedAttackDialogueHandler::~PairedAttackDialogueHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PairedAttackDialogueHandler_scalar_deleting_dtor

// @f4 0x140f86550
namespace ns_PairedStopHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPairedStopHandler@@)
class PairedStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PairedStopHandler() {}
};

// src: RTTI (slot 0 of PairedStopHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PairedStopHandler* object, unsigned int flags)
{
    object->PairedStopHandler::~PairedStopHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PairedStopHandler_scalar_deleting_dtor

// @f4 0x140f865a0
namespace ns_PerformActivationHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPerformActivationHandler@@)
class PerformActivationHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PerformActivationHandler() {}
};

// src: RTTI (slot 0 of PerformActivationHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PerformActivationHandler* object, unsigned int flags)
{
    object->PerformActivationHandler::~PerformActivationHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PerformActivationHandler_scalar_deleting_dtor

// @f4 0x140f865f0
namespace ns_PickNewIdleHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPickNewIdleHandler@@)
class PickNewIdleHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PickNewIdleHandler() {}
};

// src: RTTI (slot 0 of PickNewIdleHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PickNewIdleHandler* object, unsigned int flags)
{
    object->PickNewIdleHandler::~PickNewIdleHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PickNewIdleHandler_scalar_deleting_dtor

// @f4 0x140f86640
namespace ns_PipboyBootSequenceHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPipboyBootSequenceHandler@@)
class PipboyBootSequenceHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PipboyBootSequenceHandler() {}
};

// src: RTTI (slot 0 of PipboyBootSequenceHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyBootSequenceHandler* object, unsigned int flags)
{
    object->PipboyBootSequenceHandler::~PipboyBootSequenceHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyBootSequenceHandler_scalar_deleting_dtor

// @f4 0x140f86690
namespace ns_PitchOverrideEndHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPitchOverrideEndHandler@@)
class PitchOverrideEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PitchOverrideEndHandler() {}
};

// src: RTTI (slot 0 of PitchOverrideEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PitchOverrideEndHandler* object, unsigned int flags)
{
    object->PitchOverrideEndHandler::~PitchOverrideEndHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PitchOverrideEndHandler_scalar_deleting_dtor

// @f4 0x140f866e0
namespace ns_PitchOverrideStartHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPitchOverrideStartHandler@@)
class PitchOverrideStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PitchOverrideStartHandler() {}
};

// src: RTTI (slot 0 of PitchOverrideStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PitchOverrideStartHandler* object, unsigned int flags)
{
    object->PitchOverrideStartHandler::~PitchOverrideStartHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PitchOverrideStartHandler_scalar_deleting_dtor

// @f4 0x140f86730
namespace ns_PlayerBedEnterHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVBedEnterHandler@@)
class BedEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~BedEnterHandler() {}
};

// src: RTTI (.?AVPlayerBedEnterHandler@@)
class PlayerBedEnterHandler : public BedEnterHandler {
public:
    virtual ~PlayerBedEnterHandler() {}
};

// src: RTTI (slot 0 of PlayerBedEnterHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerBedEnterHandler* object, unsigned int flags)
{
    object->PlayerBedEnterHandler::~PlayerBedEnterHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerBedEnterHandler_scalar_deleting_dtor

// @f4 0x140f86780
namespace ns_PlayerChairEnterHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVChairEnterHandler@@)
class ChairEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ChairEnterHandler() {}
};

// src: RTTI (.?AVPlayerChairEnterHandler@@)
class PlayerChairEnterHandler : public ChairEnterHandler {
public:
    virtual ~PlayerChairEnterHandler() {}
};

// src: RTTI (slot 0 of PlayerChairEnterHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerChairEnterHandler* object, unsigned int flags)
{
    object->PlayerChairEnterHandler::~PlayerChairEnterHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerChairEnterHandler_scalar_deleting_dtor

// @f4 0x140f867d0
namespace ns_PlayerFastEquipSoundHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPlayerFastEquipSoundHandler@@)
class PlayerFastEquipSoundHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PlayerFastEquipSoundHandler() {}
};

// src: RTTI (slot 0 of PlayerFastEquipSoundHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerFastEquipSoundHandler* object, unsigned int flags)
{
    object->PlayerFastEquipSoundHandler::~PlayerFastEquipSoundHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerFastEquipSoundHandler_scalar_deleting_dtor

// @f4 0x140f86820
namespace ns_PlayerFurnitureExitHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPlayerFurnitureExitHandler@@)
class PlayerFurnitureExitHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PlayerFurnitureExitHandler() {}
};

// src: RTTI (slot 0 of PlayerFurnitureExitHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerFurnitureExitHandler* object, unsigned int flags)
{
    object->PlayerFurnitureExitHandler::~PlayerFurnitureExitHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerFurnitureExitHandler_scalar_deleting_dtor

// @f4 0x140f86870
namespace ns_PlayerSightedStateChangeHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPlayerSightedStateChangeHandler@@)
class PlayerSightedStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PlayerSightedStateChangeHandler() {}
};

// src: RTTI (slot 0 of PlayerSightedStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerSightedStateChangeHandler* object, unsigned int flags)
{
    object->PlayerSightedStateChangeHandler::~PlayerSightedStateChangeHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerSightedStateChangeHandler_scalar_deleting_dtor

// @f4 0x140f868c0
namespace ns_PlayerSneakStateChangeHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPlayerSneakStateChangeHandler@@)
class PlayerSneakStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PlayerSneakStateChangeHandler() {}
};

// src: RTTI (slot 0 of PlayerSneakStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerSneakStateChangeHandler* object, unsigned int flags)
{
    object->PlayerSneakStateChangeHandler::~PlayerSneakStateChangeHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerSneakStateChangeHandler_scalar_deleting_dtor

// @f4 0x140f86910
namespace ns_PlayerTerminalEnterHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVPlayerTerminalEnterHandler@@)
class PlayerTerminalEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~PlayerTerminalEnterHandler() {}
};

// src: RTTI (slot 0 of PlayerTerminalEnterHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerTerminalEnterHandler* object, unsigned int flags)
{
    object->PlayerTerminalEnterHandler::~PlayerTerminalEnterHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerTerminalEnterHandler_scalar_deleting_dtor

// @f4 0x140f86960
namespace ns_RagdollAndGetUpHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVRagdollAndGetUpHandler@@)
class RagdollAndGetUpHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~RagdollAndGetUpHandler() {}
};

// src: RTTI (slot 0 of RagdollAndGetUpHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RagdollAndGetUpHandler* object, unsigned int flags)
{
    object->RagdollAndGetUpHandler::~RagdollAndGetUpHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_RagdollAndGetUpHandler_scalar_deleting_dtor

// @f4 0x140f869b0
namespace ns_RagdollStartHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVRagdollStartHandler@@)
class RagdollStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~RagdollStartHandler() {}
};

// src: RTTI (slot 0 of RagdollStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RagdollStartHandler* object, unsigned int flags)
{
    object->RagdollStartHandler::~RagdollStartHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_RagdollStartHandler_scalar_deleting_dtor

// @f4 0x140f86a00
namespace ns_ReadyStateChangeHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVReadyStateChangeHandler@@)
class ReadyStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ReadyStateChangeHandler() {}
};

// src: RTTI (slot 0 of ReadyStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ReadyStateChangeHandler* object, unsigned int flags)
{
    object->ReadyStateChangeHandler::~ReadyStateChangeHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ReadyStateChangeHandler_scalar_deleting_dtor

// @f4 0x140f86a50
namespace ns_RecoilStopHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVRecoilStopHandler@@)
class RecoilStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~RecoilStopHandler() {}
};

// src: RTTI (slot 0 of RecoilStopHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RecoilStopHandler* object, unsigned int flags)
{
    object->RecoilStopHandler::~RecoilStopHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_RecoilStopHandler_scalar_deleting_dtor

// @f4 0x140f86aa0
namespace ns_ReevaluateGraphStateHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVReevaluateGraphStateHandler@@)
class ReevaluateGraphStateHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ReevaluateGraphStateHandler() {}
};

// src: RTTI (slot 0 of ReevaluateGraphStateHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ReevaluateGraphStateHandler* object, unsigned int flags)
{
    object->ReevaluateGraphStateHandler::~ReevaluateGraphStateHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ReevaluateGraphStateHandler_scalar_deleting_dtor

// @f4 0x140f86af0
namespace ns_RelaxedStateChangeHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVRelaxedStateChangeHandler@@)
class RelaxedStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~RelaxedStateChangeHandler() {}
};

// src: RTTI (slot 0 of RelaxedStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RelaxedStateChangeHandler* object, unsigned int flags)
{
    object->RelaxedStateChangeHandler::~RelaxedStateChangeHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_RelaxedStateChangeHandler_scalar_deleting_dtor

// @f4 0x140f86b40
namespace ns_ReloadCompleteHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVReloadCompleteHandler@@)
class ReloadCompleteHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ReloadCompleteHandler() {}
};

// src: RTTI (slot 0 of ReloadCompleteHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ReloadCompleteHandler* object, unsigned int flags)
{
    object->ReloadCompleteHandler::~ReloadCompleteHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ReloadCompleteHandler_scalar_deleting_dtor

// @f4 0x140f86b90
namespace ns_ReloadStateChangeHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVReloadStateChangeHandler@@)
class ReloadStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ReloadStateChangeHandler() {}
};

// src: RTTI (slot 0 of ReloadStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ReloadStateChangeHandler* object, unsigned int flags)
{
    object->ReloadStateChangeHandler::~ReloadStateChangeHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ReloadStateChangeHandler_scalar_deleting_dtor

// @f4 0x140f86be0
namespace ns_RemoveRagdollHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVRemoveRagdollHandler@@)
class RemoveRagdollHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~RemoveRagdollHandler() {}
};

// src: RTTI (slot 0 of RemoveRagdollHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RemoveRagdollHandler* object, unsigned int flags)
{
    object->RemoveRagdollHandler::~RemoveRagdollHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_RemoveRagdollHandler_scalar_deleting_dtor

// @f4 0x140f86c30
namespace ns_RightHandSpellCastHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVRightHandSpellCastHandler@@)
class RightHandSpellCastHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~RightHandSpellCastHandler() {}
};

// src: RTTI (slot 0 of RightHandSpellCastHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RightHandSpellCastHandler* object, unsigned int flags)
{
    object->RightHandSpellCastHandler::~RightHandSpellCastHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_RightHandSpellCastHandler_scalar_deleting_dtor

// @f4 0x140f86c80
namespace ns_RightHandSpellFireHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVRightHandSpellFireHandler@@)
class RightHandSpellFireHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~RightHandSpellFireHandler() {}
};

// src: RTTI (slot 0 of RightHandSpellFireHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RightHandSpellFireHandler* object, unsigned int flags)
{
    object->RightHandSpellFireHandler::~RightHandSpellFireHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_RightHandSpellFireHandler_scalar_deleting_dtor

// @f4 0x140f86cd0
namespace ns_SandManKillHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVSandManKillHandler@@)
class SandManKillHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~SandManKillHandler() {}
};

// src: RTTI (slot 0 of SandManKillHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SandManKillHandler* object, unsigned int flags)
{
    object->SandManKillHandler::~SandManKillHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_SandManKillHandler_scalar_deleting_dtor

// @f4 0x140f86d20
namespace ns_SightedStateChangeHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVSightedStateChangeHandler@@)
class SightedStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~SightedStateChangeHandler() {}
};

// src: RTTI (slot 0 of SightedStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SightedStateChangeHandler* object, unsigned int flags)
{
    object->SightedStateChangeHandler::~SightedStateChangeHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_SightedStateChangeHandler_scalar_deleting_dtor

// @f4 0x140f86d70
namespace ns_SneakStateChangeHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVSneakStateChangeHandler@@)
class SneakStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~SneakStateChangeHandler() {}
};

// src: RTTI (slot 0 of SneakStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SneakStateChangeHandler* object, unsigned int flags)
{
    object->SneakStateChangeHandler::~SneakStateChangeHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_SneakStateChangeHandler_scalar_deleting_dtor

// @f4 0x140f86dc0
namespace ns_StaggeredStopHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVStaggeredStopHandler@@)
class StaggeredStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~StaggeredStopHandler() {}
};

// src: RTTI (slot 0 of StaggeredStopHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StaggeredStopHandler* object, unsigned int flags)
{
    object->StaggeredStopHandler::~StaggeredStopHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_StaggeredStopHandler_scalar_deleting_dtor

// @f4 0x140f86e10
namespace ns_StartFloatingHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVStartFloatingHandler@@)
class StartFloatingHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~StartFloatingHandler() {}
};

// src: RTTI (slot 0 of StartFloatingHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StartFloatingHandler* object, unsigned int flags)
{
    object->StartFloatingHandler::~StartFloatingHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_StartFloatingHandler_scalar_deleting_dtor

// @f4 0x140f86e60
namespace ns_StartPCapVoiceHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVStartPCapVoiceHandler@@)
class StartPCapVoiceHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~StartPCapVoiceHandler() {}
};

// src: RTTI (slot 0 of StartPCapVoiceHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StartPCapVoiceHandler* object, unsigned int flags)
{
    object->StartPCapVoiceHandler::~StartPCapVoiceHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_StartPCapVoiceHandler_scalar_deleting_dtor

// @f4 0x140f86eb0
namespace ns_StopFloatingHandler_scalar_deleting_dtor {
class Actor;
class BSFixedString;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

template<class Receiver, class Event>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor() {}

    IHandlerFunctor* StopFloatingHandler_scalar_deleting_dtor(uint8_t deleteFlags);
};

template<class Receiver, class Event>
IHandlerFunctor<Receiver, Event>* IHandlerFunctor<Receiver, Event>::StopFloatingHandler_scalar_deleting_dtor(uint8_t deleteFlags)
{
    this->IHandlerFunctor::~IHandlerFunctor();
    if (deleteFlags & 1)
        ReleaseMemory(this);
    return this;
}

template class IHandlerFunctor<Actor, BSFixedString>;
}   // namespace ns_StopFloatingHandler_scalar_deleting_dtor

// @f4 0x140f86f00
namespace ns_StopMountCameraHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVStopMountCameraHandler@@)
class StopMountCameraHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~StopMountCameraHandler() {}
};

// src: RTTI (slot 0 of StopMountCameraHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StopMountCameraHandler* object, unsigned int flags)
{
    object->StopMountCameraHandler::~StopMountCameraHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_StopMountCameraHandler_scalar_deleting_dtor

// @f4 0x140f86f50
namespace ns_SyncDeferDeathHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVSyncDeferDeathHandler@@)
class SyncDeferDeathHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~SyncDeferDeathHandler() {}
};

// src: RTTI (slot 0 of SyncDeferDeathHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SyncDeferDeathHandler* object, unsigned int flags)
{
    object->SyncDeferDeathHandler::~SyncDeferDeathHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_SyncDeferDeathHandler_scalar_deleting_dtor

// @f4 0x140f86fa0
namespace ns_SyncEarlyExitHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVSyncEarlyExitHandler@@)
class SyncEarlyExitHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~SyncEarlyExitHandler() {}
};

// src: RTTI (slot 0 of SyncEarlyExitHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SyncEarlyExitHandler* object, unsigned int flags)
{
    object->SyncEarlyExitHandler::~SyncEarlyExitHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_SyncEarlyExitHandler_scalar_deleting_dtor

// @f4 0x140f86ff0
namespace ns_UncullBoneHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVUncullBoneHandler@@)
class UncullBoneHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~UncullBoneHandler() {}
};

// src: RTTI (slot 0 of UncullBoneHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(UncullBoneHandler* object, unsigned int flags)
{
    object->UncullBoneHandler::~UncullBoneHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_UncullBoneHandler_scalar_deleting_dtor

// @f4 0x140f87040
namespace ns_UncullFurnitureBoneHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVUncullFurnitureBoneHandler@@)
class UncullFurnitureBoneHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~UncullFurnitureBoneHandler() {}
};

// src: RTTI (slot 0 of UncullFurnitureBoneHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(UncullFurnitureBoneHandler* object, unsigned int flags)
{
    object->UncullFurnitureBoneHandler::~UncullFurnitureBoneHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_UncullFurnitureBoneHandler_scalar_deleting_dtor

// @f4 0x140f87090
namespace ns_UncullWeaponsHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVUncullWeaponsHandler@@)
class UncullWeaponsHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~UncullWeaponsHandler() {}
};

// src: RTTI (slot 0 of UncullWeaponsHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(UncullWeaponsHandler* object, unsigned int flags)
{
    object->UncullWeaponsHandler::~UncullWeaponsHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_UncullWeaponsHandler_scalar_deleting_dtor

// @f4 0x140f870e0
namespace ns_UpdateSightedHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVUpdateSightedHandler@@)
class UpdateSightedHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~UpdateSightedHandler() {}
};

// src: RTTI (slot 0 of UpdateSightedHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(UpdateSightedHandler* object, unsigned int flags)
{
    object->UpdateSightedHandler::~UpdateSightedHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_UpdateSightedHandler_scalar_deleting_dtor

// @f4 0x140f87130
namespace ns_UseStealthBoyHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVUseStealthBoyHandler@@)
class UseStealthBoyHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~UseStealthBoyHandler() {}
};

// src: RTTI (slot 0 of UseStealthBoyHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(UseStealthBoyHandler* object, unsigned int flags)
{
    object->UseStealthBoyHandler::~UseStealthBoyHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_UseStealthBoyHandler_scalar_deleting_dtor

// @f4 0x140f87180
namespace ns_UseStimpakHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVUseStimpakHandler@@)
class UseStimpakHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~UseStimpakHandler() {}
};

// src: RTTI (slot 0 of UseStimpakHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(UseStimpakHandler* object, unsigned int flags)
{
    object->UseStimpakHandler::~UseStimpakHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_UseStimpakHandler_scalar_deleting_dtor

// @f4 0x140f871d0
namespace ns_VoiceSpellCastHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVVoiceSpellCastHandler@@)
class VoiceSpellCastHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~VoiceSpellCastHandler() {}
};

// src: RTTI (slot 0 of VoiceSpellCastHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(VoiceSpellCastHandler* object, unsigned int flags)
{
    object->VoiceSpellCastHandler::~VoiceSpellCastHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_VoiceSpellCastHandler_scalar_deleting_dtor

// @f4 0x140f87220
namespace ns_VoiceSpellFireHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVVoiceSpellFireHandler@@)
class VoiceSpellFireHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~VoiceSpellFireHandler() {}
};

// src: RTTI (slot 0 of VoiceSpellFireHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(VoiceSpellFireHandler* object, unsigned int flags)
{
    object->VoiceSpellFireHandler::~VoiceSpellFireHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_VoiceSpellFireHandler_scalar_deleting_dtor

// @f4 0x140f87270
namespace ns_WeaponAttachHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVWeaponAttachHandler@@)
class WeaponAttachHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponAttachHandler() {}
};

// src: RTTI (slot 0 of WeaponAttachHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponAttachHandler* object, unsigned int flags)
{
    object->WeaponAttachHandler::~WeaponAttachHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_WeaponAttachHandler_scalar_deleting_dtor

// @f4 0x140f872c0
namespace ns_WeaponBeginDrawHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVWeaponBeginDrawHandler@@)
class WeaponBeginDrawHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponBeginDrawHandler() {}
};

// src: RTTI (slot 0 of WeaponBeginDrawHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponBeginDrawHandler* object, unsigned int flags)
{
    object->WeaponBeginDrawHandler::~WeaponBeginDrawHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_WeaponBeginDrawHandler_scalar_deleting_dtor

// @f4 0x140f87310
namespace ns_WeaponBeginSheatheHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVWeaponBeginSheatheHandler@@)
class WeaponBeginSheatheHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponBeginSheatheHandler() {}
};

// src: RTTI (slot 0 of WeaponBeginSheatheHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponBeginSheatheHandler* object, unsigned int flags)
{
    object->WeaponBeginSheatheHandler::~WeaponBeginSheatheHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_WeaponBeginSheatheHandler_scalar_deleting_dtor

// @f4 0x140f87360
namespace ns_WeaponDetachHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVWeaponDetachHandler@@)
class WeaponDetachHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponDetachHandler() {}
};

// src: RTTI (slot 0 of WeaponDetachHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponDetachHandler* object, unsigned int flags)
{
    object->WeaponDetachHandler::~WeaponDetachHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_WeaponDetachHandler_scalar_deleting_dtor

// @f4 0x140f873b0
namespace ns_WeaponDrawHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVWeaponDrawHandler@@)
class WeaponDrawHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponDrawHandler() {}
};

// src: RTTI (slot 0 of WeaponDrawHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponDrawHandler* object, unsigned int flags)
{
    object->WeaponDrawHandler::~WeaponDrawHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_WeaponDrawHandler_scalar_deleting_dtor

// @f4 0x140f87400
namespace ns_WeaponFireHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVWeaponFireHandler@@)
class WeaponFireHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponFireHandler() {}
};

// src: RTTI (slot 0 of WeaponFireHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponFireHandler* object, unsigned int flags)
{
    object->WeaponFireHandler::~WeaponFireHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_WeaponFireHandler_scalar_deleting_dtor

// @f4 0x140f87450
namespace ns_WeaponSheatheHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVWeaponSheatheHandler@@)
class WeaponSheatheHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponSheatheHandler() {}
};

// src: RTTI (slot 0 of WeaponSheatheHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponSheatheHandler* object, unsigned int flags)
{
    object->WeaponSheatheHandler::~WeaponSheatheHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_WeaponSheatheHandler_scalar_deleting_dtor

// @f4 0x140f874a0
namespace ns_WeaponSwingHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (.?AVWeaponSwingHandler@@)
class WeaponSwingHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponSwingHandler() {}
};

// src: RTTI (slot 0 of WeaponSwingHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponSwingHandler* object, unsigned int flags)
{
    object->WeaponSwingHandler::~WeaponSwingHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_WeaponSwingHandler_scalar_deleting_dtor

// @f4 0x140f874f0
namespace ns_ZeroPitchHandler_scalar_deleting_dtor {
struct MemoryManager;

struct ZeroPitchHandler
{
    const void* vtable;
};

extern const void* IHandlerFunctor_Actor_BSFixedString_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ZeroPitchHandler* ZeroPitchHandler_scalar_deleting_dtor(ZeroPitchHandler* handler, uint32_t destructionFlags)
{
    handler->vtable = IHandlerFunctor_Actor_BSFixedString_vftable;
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, handler, false);
    }
    return handler;
}
}   // namespace ns_ZeroPitchHandler_scalar_deleting_dtor

// @f4 0x140f87560  bscore/BSTScatterTable.h:209

struct EventContext;
struct EventSource;

struct EventBinding
{
    FixedString name;
    EventSource* source;
    EventContext* context;
};

void BSFixedString_ctor_2(FixedString* destination, const FixedString& source);

void BSTScatterTableKernel_ConstructEntry_IHandlerFunctor_256(EventBinding* binding, EventContext* context, const FixedString& name,
    EventSource* const& source)
{
    if (binding)
    {
        BSFixedString_ctor_2(&binding->name, name);
        binding->source = source;
        binding->context = context;
    }
}

// @f4 0x140f875b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_ActionActivateDoneHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char ActionActivateDoneHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_ActionActivateDoneHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &ActionActivateDoneHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_ActionActivateDoneHandler

// @f4 0x140f87610  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AddRagdollHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AddRagdollHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AddRagdollHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AddRagdollHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AddRagdollHandler

// @f4 0x140f87670  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AlertStateChangeHandler {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

class AlertStateChangeHandler
{
public:
    AlertStateChangeHandler() : state(0) {}
    virtual ~AlertStateChangeHandler();

private:
    uint32_t state;
};

AlertStateChangeHandler* BSTDerivedCreator_Create_AlertStateChangeHandler()
{
    void* memory = Allocate(sizeof(AlertStateChangeHandler));
    return memory ? new (memory) AlertStateChangeHandler : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_AlertStateChangeHandler

// @f4 0x140f876d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AllowRotationHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AllowRotationHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AllowRotationHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AllowRotationHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AllowRotationHandler

// @f4 0x140f87730  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AnimatedCameraDeltaStartHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AnimatedCameraDeltaStartHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AnimatedCameraDeltaStartHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AnimatedCameraDeltaStartHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AnimatedCameraDeltaStartHandler

// @f4 0x140f87790  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AnimatedCameraEndHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AnimatedCameraEndHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AnimatedCameraEndHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AnimatedCameraEndHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AnimatedCameraEndHandler

// @f4 0x140f877f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AnimatedCameraStartHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AnimatedCameraStartHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AnimatedCameraStartHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AnimatedCameraStartHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AnimatedCameraStartHandler

// @f4 0x140f87850  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AnimationDrivenHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AnimationDrivenHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AnimationDrivenHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AnimationDrivenHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AnimationDrivenHandler

// @f4 0x140f878b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AnimationObjectDrawHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AnimationObjectDrawHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AnimationObjectDrawHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AnimationObjectDrawHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AnimationObjectDrawHandler

// @f4 0x140f87910  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AnimationObjectLoadHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AnimationObjectLoadHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AnimationObjectLoadHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AnimationObjectLoadHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AnimationObjectLoadHandler

// @f4 0x140f87970  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AnticipateAttackHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AnticipateAttackHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AnticipateAttackHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AnticipateAttackHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AnticipateAttackHandler

// @f4 0x140f879d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_ArrowAttachHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char ArrowAttachHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_ArrowAttachHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &ArrowAttachHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_ArrowAttachHandler

// @f4 0x140f87a30  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_ArrowDetachHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char ArrowDetachHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_ArrowDetachHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &ArrowDetachHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_ArrowDetachHandler

// @f4 0x140f87a90  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AttachReferenceHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AttachReferenceHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AttachReferenceHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AttachReferenceHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AttachReferenceHandler

// @f4 0x140f87af0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AttackStateChangeHandler0 {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AttackStateChangeHandler0_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AttackStateChangeHandler0()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AttackStateChangeHandler0_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AttackStateChangeHandler0

// @f4 0x140f87b50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AttackStateChangeHandler1 {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AttackStateChangeHandler1_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AttackStateChangeHandler1()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AttackStateChangeHandler1_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AttackStateChangeHandler1

// @f4 0x140f87bb0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AttackStateChangeHandler2 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct AttackStateChangeHandler2
{
    virtual ~AttackStateChangeHandler2();
    uint32_t referenceCount;
    AttackStateChangeHandler2() : referenceCount(0) {}
};

AttackStateChangeHandler2* BSTDerivedCreator_Create_AttackStateChangeHandler2()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(AttackStateChangeHandler2), 0, false);
    return memory ? new (memory) AttackStateChangeHandler2 : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_AttackStateChangeHandler2

// @f4 0x140f87c10  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AttackStateChangeHandler3 {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AttackStateChangeHandler3_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AttackStateChangeHandler3()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AttackStateChangeHandler3_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AttackStateChangeHandler3

// @f4 0x140f87c70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AttackStateChangeHandler4 {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AttackStateChangeHandler4_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AttackStateChangeHandler4()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AttackStateChangeHandler4_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AttackStateChangeHandler4

// @f4 0x140f87cd0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AttackStateChangeHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AttackStateChangeHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AttackStateChangeHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AttackStateChangeHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AttackStateChangeHandler

// @f4 0x140f87d30  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AttackStopHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AttackStopHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AttackStopHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AttackStopHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AttackStopHandler

// @f4 0x140f87d90  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AttackWinEndHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AttackWinEndHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AttackWinEndHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AttackWinEndHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AttackWinEndHandler

// @f4 0x140f87df0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AttackWinStartHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AttackWinStartHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AttackWinStartHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AttackWinStartHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AttackWinStartHandler

// @f4 0x140f87e50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AwakeSoundFadeHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AwakeSoundFadeHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AwakeSoundFadeHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AwakeSoundFadeHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AwakeSoundFadeHandler

// @f4 0x140f87eb0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AwakeSoundPauseHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AwakeSoundPauseHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AwakeSoundPauseHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AwakeSoundPauseHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AwakeSoundPauseHandler

// @f4 0x140f87f10  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AwakeSoundResumeHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char AwakeSoundResumeHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_AwakeSoundResumeHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &AwakeSoundResumeHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_AwakeSoundResumeHandler

// @f4 0x140f87f70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AwakeSoundStopHandler {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

class Actor;
class BSFixedString;

// Animation-event handler interface with an intrusive reference count.
template <class Owner, class Key>
class IHandlerFunctor
{
public:
    IHandlerFunctor() : refCount(0) {}
    virtual ~IHandlerFunctor() {}
    virtual bool Handle(Owner* owner, const Key& key) = 0;

    uint32_t refCount;  // 0x08
};

// Handler that stops the awake sound.
class AwakeSoundStopHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    bool Handle(Actor* owner, const BSFixedString& key);

    void* operator new(size_t size) { return GameHeapAllocate(size); }
};

// BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>>.
class AwakeSoundStopHandlerCreator
{
public:
    IHandlerFunctor<Actor, BSFixedString>* BSTDerivedCreator_Create_AwakeSoundStopHandler();
};

// Creates a new handler on the game heap.
IHandlerFunctor<Actor, BSFixedString>* AwakeSoundStopHandlerCreator::BSTDerivedCreator_Create_AwakeSoundStopHandler()
{
    return new AwakeSoundStopHandler;
}
}   // namespace ns_BSTDerivedCreator_Create_AwakeSoundStopHandler

// @f4 0x140f87fd0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_BedEnterHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char BedEnterHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_BedEnterHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &BedEnterHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_BedEnterHandler

// @f4 0x140f88030  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_BedFurnitureExitHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char BedFurnitureExitHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_BedFurnitureExitHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &BedFurnitureExitHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_BedFurnitureExitHandler

// @f4 0x140f88090  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_BowDrawnHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char BowDrawnHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_BowDrawnHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &BowDrawnHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_BowDrawnHandler

// @f4 0x140f880f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_BowReleaseHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char BowReleaseHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_BowReleaseHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &BowReleaseHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_BowReleaseHandler

// @f4 0x140f88150  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_BowZoomStartHandler {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct __declspec(novtable) CameraInputHandler
{
    virtual ~CameraInputHandler() throw();
    uint32_t flags;

    CameraInputHandler() throw() : flags(0) {}
};

class BowZoomStartHandler : public CameraInputHandler
{
public:
    virtual ~BowZoomStartHandler() throw();
};

BowZoomStartHandler* BSTDerivedCreator_Create_BowZoomStartHandler()
{
    void* memory = Allocate(sizeof(BowZoomStartHandler));
    return memory ? new (memory) BowZoomStartHandler : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_BowZoomStartHandler

// @f4 0x140f881b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_BowZoomStopHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char BowZoomStopHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_BowZoomStopHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &BowZoomStopHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_BowZoomStopHandler

// @f4 0x140f88210  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CameraOverrideStartHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char CameraOverrideStartHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_CameraOverrideStartHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &CameraOverrideStartHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_CameraOverrideStartHandler

// @f4 0x140f88270  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CameraOverrideStopHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char CameraOverrideStopHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_CameraOverrideStopHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &CameraOverrideStopHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_CameraOverrideStopHandler

// @f4 0x140f882d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CameraShakeHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char CameraShakeHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_CameraShakeHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &CameraShakeHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_CameraShakeHandler

// @f4 0x140f88330  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_ChairEnterHandler {
struct MemoryPool;

class ChairEnterHandler
{
public:
    virtual void unknown000();
    uint32_t count;

    ChairEnterHandler() : count(0) {}
};

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void* MemoryManager_Allocate(MemoryPool* pool, uint32_t size, uint32_t flags, uint32_t reserved);

extern MemoryPool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

ChairEnterHandler* BSTDerivedCreator_Create_ChairEnterHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ChairEnterHandler), 0, 0);
    if (memory != NULL)
        return new (memory) ChairEnterHandler();
    return NULL;
}
}   // namespace ns_BSTDerivedCreator_Create_ChairEnterHandler

// @f4 0x140f88390  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_ChairFurnitureExitHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ChairFurnitureExitHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_ChairFurnitureExitHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(0x10));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(obj + 1) = 0;
        obj[0] = ChairFurnitureExitHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_ChairFurnitureExitHandler

// @f4 0x140f883f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CullFurnitureBoneHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t CullFurnitureBoneHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_CullFurnitureBoneHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = CullFurnitureBoneHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_CullFurnitureBoneHandler

// @f4 0x140f88450  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CullWeaponsHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t CullWeaponsHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_CullWeaponsHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = CullWeaponsHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_CullWeaponsHandler

// @f4 0x140f884b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_DeathEmoteHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t DeathEmoteHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_DeathEmoteHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DeathEmoteHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_DeathEmoteHandler

// @f4 0x140f88510  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_DeathStopHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t DeathStopHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_DeathStopHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DeathStopHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_DeathStopHandler

// @f4 0x140f88570  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_DesyncInteractionHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t DesyncInteractionHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_DesyncInteractionHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DesyncInteractionHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_DesyncInteractionHandler

// @f4 0x140f885d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_DisableCharacterBumperHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t DisableCharacterBumperHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_DisableCharacterBumperHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DisableCharacterBumperHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_DisableCharacterBumperHandler

// @f4 0x140f88630  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_DisableCharacterPitchHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t DisableCharacterPitchHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_DisableCharacterPitchHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DisableCharacterPitchHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_DisableCharacterPitchHandler

// @f4 0x140f88690  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_DisableCollisionHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t DisableCollisionHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_DisableCollisionHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DisableCollisionHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_DisableCollisionHandler

// @f4 0x140f886f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_DoNotInterruptAnimationHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t DoNotInterruptAnimationHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_DoNotInterruptAnimationHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DoNotInterruptAnimationHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_DoNotInterruptAnimationHandler

// @f4 0x140f88750  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_EjectShellCasingHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t EjectShellCasingHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_EjectShellCasingHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = EjectShellCasingHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_EjectShellCasingHandler

// @f4 0x140f887b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_EnableCharacterBumperHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t EnableCharacterBumperHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_EnableCharacterBumperHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = EnableCharacterBumperHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_EnableCharacterBumperHandler

// @f4 0x140f88810  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_EnableCharacterPitchHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t EnableCharacterPitchHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_EnableCharacterPitchHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = EnableCharacterPitchHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_EnableCharacterPitchHandler

// @f4 0x140f88870  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_EnableCollisionHandler {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Initialises the heap the first time it is used.
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);


template <class Owner, class Event>
class IHandlerFunctor;

// Intrusive reference count.
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

// Animation-event handler that turns an actor's collision back on.  src: RTTI
class EnableCollisionHandler : public BSIntrusiveRefCounted {
public:
    EnableCollisionHandler() {}

    virtual ~EnableCollisionHandler();
    virtual bool ExecuteHandler(Actor& actor, const BSFixedString& event);
};

// Factory entry creating one derived handler type.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator {
    virtual ~BSTDerivedCreator();
    virtual Derived* Create();
};

// Allocates a new handler from the engine heap.
template <>
EnableCollisionHandler* BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString> >::Create()  // src: RTTI
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(EnableCollisionHandler), 0, false);
    return memory ? new (memory) EnableCollisionHandler() : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_EnableCollisionHandler

// @f4 0x140f888d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_EndSummonAnimationHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t EndSummonAnimationHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_EndSummonAnimationHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = EndSummonAnimationHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_EndSummonAnimationHandler

// @f4 0x140f88930  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_FaceEmotionalIdleHandler {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class Actor;
class BSFixedString;

// The interface of the handlers run for a target and a key; reference-counted.  src: RTTI
template <class Target, class Key>
class __declspec(novtable) IHandlerFunctor {
public:
    IHandlerFunctor() : refCount(0) {}

    virtual void Unknown0() = 0;

    void* operator new(size_t size) { return MemoryManager_Allocate(GetMemoryManager(), size, 0, false); }

    uint32_t refCount;
};

// The handler for emotional facial idles.  src: RTTI
class FaceEmotionalIdleHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual void Unknown0();
};

// Creates objects of one derived type for a factory.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator {
    virtual void Unknown0();
    virtual Base* Create();
};

// src: RTTI (virtual function 1 of the creator: builds a new object of the derived type)
template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::Create()
{
    return new Derived;
}

template IHandlerFunctor<Actor, BSFixedString>*
BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString> >::Create();
}   // namespace ns_BSTDerivedCreator_Create_FaceEmotionalIdleHandler

// @f4 0x140f88990  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_FlightActionEndHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t FlightActionEndHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_FlightActionEndHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = FlightActionEndHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_FlightActionEndHandler

// @f4 0x140f889f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_FlightActionEntryEndHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t FlightActionEntryEndHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_FlightActionEntryEndHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = FlightActionEntryEndHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_FlightActionEntryEndHandler

// @f4 0x140f88a50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_FlightActionGrabHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t FlightActionGrabHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_FlightActionGrabHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = FlightActionGrabHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_FlightActionGrabHandler

// @f4 0x140f88ab0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_FlightActionHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t FlightActionHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_FlightActionHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = FlightActionHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_FlightActionHandler

// @f4 0x140f88b10  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_FlightActionReleaseHandler {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern char FlightActionReleaseHandler_vftable;                 // ??_7FlightActionReleaseHandler@@6B@

extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void* MemoryManager_Allocate(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler {
    void* vtbl;
    int refcount;
};

Handler* BSTDerivedCreator_Create_FlightActionReleaseHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handler* p = (Handler*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &FlightActionReleaseHandler_vftable;
        return p;
    }
    return p;
}
}   // namespace ns_BSTDerivedCreator_Create_FlightActionReleaseHandler

// @f4 0x140f88b70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_FlightCrashLandStartHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t FlightCrashLandStartHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_FlightCrashLandStartHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = FlightCrashLandStartHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_FlightCrashLandStartHandler

// @f4 0x140f88bd0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_FlightCruisingHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t FlightCruisingHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_FlightCruisingHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = FlightCruisingHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_FlightCruisingHandler

// @f4 0x140f88c30  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_FlightHoveringHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t FlightHoveringHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_FlightHoveringHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = FlightHoveringHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_FlightHoveringHandler

// @f4 0x140f88c90  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_FlightLandEndHandler {
// BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString>>::Create  // src: PDB 1.10.155
// Allocates a FlightLandEndHandler and sets its reference count and vtable.

extern int MemoryManager_Instance_uiinitFence;     // MemoryManager init fence
extern char MemoryManager_Instance_cbuffer[];  // MemoryManager instance buffer
extern void* FlightLandEndHandler_vftable;   // FlightLandEndHandler vftable

void MemoryManager_UpdateInitState(char* buffer, int* fence);  // src: PDB 1.10.155 -> MemoryManager::UpdateInitState
void* MemoryManager_Allocate(char* buffer, unsigned int size, void* a3, bool a4);  // src: PDB 1.10.155 -> MemoryManager::Allocate

struct Handler
{
    void* vftable;
    int uiRefCount;
};

void* BSTDerivedCreator_Create_FlightLandEndHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Handler* result = (Handler*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x10u, nullptr, false);
    if (result != nullptr)
    {
        result->uiRefCount = 0;
        result->vftable = &FlightLandEndHandler_vftable;
        return result;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_FlightLandEndHandler

// @f4 0x140f88cf0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_FlightLandHandler {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class FlightLandHandler {
public:
    virtual ~FlightLandHandler();
    FlightLandHandler() : referenceCount(0) {}

private:
    uint32_t referenceCount;
};

FlightLandHandler* BSTDerivedCreator_Create_FlightLandHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(FlightLandHandler), 0, false);
    if (storage)
        return new (storage) FlightLandHandler;
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_FlightLandHandler

// @f4 0x140f88d50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_FlightLandingHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t FlightLandingHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_FlightLandingHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = FlightLandingHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_FlightLandingHandler

// @f4 0x140f88db0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_FlightPerchingHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t FlightPerchingHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_FlightPerchingHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = FlightPerchingHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_FlightPerchingHandler

// @f4 0x140f88e10  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_FlightTakeOffHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t FlightTakeOffHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_FlightTakeOffHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = FlightTakeOffHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_FlightTakeOffHandler

// @f4 0x140f88e70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_GetUpEndHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t GetUpEndHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_GetUpEndHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = GetUpEndHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_GetUpEndHandler

// @f4 0x140f88ed0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_GetUpStartHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t GetUpStartHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_GetUpStartHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = GetUpStartHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_GetUpStartHandler

// @f4 0x140f88f30  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_GunDownStateChangeHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t GunDownStateChangeHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_GunDownStateChangeHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = GunDownStateChangeHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_GunDownStateChangeHandler

// @f4 0x140f88f90  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_HeadTrackingOffHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t HeadTrackingOffHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_HeadTrackingOffHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = HeadTrackingOffHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_HeadTrackingOffHandler

// @f4 0x140f88ff0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_HeadTrackingOnHandler {
// BSTDerivedCreator_Create_HeadTrackingOnHandler: virtual function slot 1 of ?$BSTDerivedCreator@VHeadTrackingOnHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@.
// Lazily initialises the shared heap, allocates an object, and stamps the HeadTrackingOnHandler vftable.
// src: RTTI (??_7HeadTrackingOnHandler@@6B@ vftable reference)
extern int32_t MemoryManager_Instance_uiinitFence;                 // global allocator initialisation state
extern uint8_t MemoryManager_Instance_cbuffer;                 // global allocator storage
extern void MemoryManager_UpdateInitState(void* a1, void* a2);
extern void* MemoryManager_Allocate(void* allocator, size_t size, uint32_t a3, uint32_t a4);
extern void* HeadTrackingOnHandler_vftable;                   // ??_7HeadTrackingOnHandler@@6B@

// The handler is a 16-byte object: vtable pointer at +0x00, one dword at +0x08.
struct HeadTrackingOnHandler {
    void* vtable;                             // +0x00
    uint32_t uiRefCount;                         // +0x08
};

void* BSTDerivedCreator_Create_HeadTrackingOnHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* object = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
    if (object) {
        HeadTrackingOnHandler* p = (HeadTrackingOnHandler*)object;
        p->vtable = &HeadTrackingOnHandler_vftable;
        p->uiRefCount = 0;
        return object;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_HeadTrackingOnHandler

// @f4 0x140f89050  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_HeadTrackingRotationOffHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t HeadTrackingRotationOffHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_HeadTrackingRotationOffHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = HeadTrackingRotationOffHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_HeadTrackingRotationOffHandler

// @f4 0x140f890b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_HeadTrackingRotationOnHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t HeadTrackingRotationOnHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_HeadTrackingRotationOnHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = HeadTrackingRotationOnHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_HeadTrackingRotationOnHandler

// @f4 0x140f89110  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_HitFrameHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t HitFrameHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_HitFrameHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = HitFrameHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_HitFrameHandler

// @f4 0x140f89170  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_HolotapeLoadedHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t HolotapeLoadedHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_HolotapeLoadedHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = HolotapeLoadedHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_HolotapeLoadedHandler

// @f4 0x140f891d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_IdleDialogueEnterHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IdleDialogueEnterHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_IdleDialogueEnterHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = IdleDialogueEnterHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_IdleDialogueEnterHandler

// @f4 0x140f89230  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_IdleDialogueExitHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IdleDialogueExitHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_IdleDialogueExitHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = IdleDialogueExitHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_IdleDialogueExitHandler

// @f4 0x140f89290  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_IdleFlavorHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IdleFlavorHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_IdleFlavorHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = IdleFlavorHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_IdleFlavorHandler

// @f4 0x140f892f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_InterruptCastHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t InterruptCastHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_InterruptCastHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = InterruptCastHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_InterruptCastHandler

// @f4 0x140f89350  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_JumpAnimEventHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t JumpAnimEventHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_JumpAnimEventHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = JumpAnimEventHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_JumpAnimEventHandler

// @f4 0x140f893b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_KillActorHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t KillActorHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_KillActorHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = KillActorHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_KillActorHandler

// @f4 0x140f89410  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_KillMoveEndHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t KillMoveEndHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_KillMoveEndHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = KillMoveEndHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_KillMoveEndHandler

// @f4 0x140f89470  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_KillMoveStartHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t KillMoveStartHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_KillMoveStartHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = KillMoveStartHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_KillMoveStartHandler

// @f4 0x140f894d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_KnockdownHandler {
// vtable of KnockdownHandler (src: RTTI)
extern const void* const KnockdownHandler_vftable[];

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// IHandlerFunctor<Actor, BSFixedString> subclass for knockdown animation events.
struct KnockdownHandler {
    const void* const* vtable; // 00
    uint32_t refCount;         // 08
};

// src: RTTI BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString>> (creates one handler)
KnockdownHandler* CreateKnockdownHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    KnockdownHandler* handler =
        static_cast<KnockdownHandler*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(KnockdownHandler), 0, false));
    if (handler) {
        handler->refCount = 0;
        handler->vtable = KnockdownHandler_vftable;
        return handler;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_KnockdownHandler

// @f4 0x140f89530  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_KnockdownTargetHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t KnockdownTargetHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_KnockdownTargetHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = KnockdownTargetHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_KnockdownTargetHandler

// @f4 0x140f89590  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_LeftHandSpellCastHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t LeftHandSpellCastHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_LeftHandSpellCastHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = LeftHandSpellCastHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_LeftHandSpellCastHandler

// @f4 0x140f895f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_LeftHandSpellFireHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t LeftHandSpellFireHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_LeftHandSpellFireHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = LeftHandSpellFireHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_LeftHandSpellFireHandler

// @f4 0x140f89650  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_LoopingActivateHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t LoopingActivateHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_LoopingActivateHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = LoopingActivateHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_LoopingActivateHandler

// @f4 0x140f896b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_MotionDrivenHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MotionDrivenHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_MotionDrivenHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = MotionDrivenHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_MotionDrivenHandler

// @f4 0x140f89710  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_MountDismountEndHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MountDismountEndHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_MountDismountEndHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = MountDismountEndHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_MountDismountEndHandler

// @f4 0x140f89770  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_NPCAttachHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NPCAttachHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_NPCAttachHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = NPCAttachHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_NPCAttachHandler

// @f4 0x140f897d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_NPCDetachHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NPCDetachHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_NPCDetachHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = NPCDetachHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_NPCDetachHandler

// @f4 0x140f89830  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_PairedAttackDialogueHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PairedAttackDialogueHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_PairedAttackDialogueHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = PairedAttackDialogueHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_PairedAttackDialogueHandler

// @f4 0x140f89890  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_PairedStopHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PairedStopHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_PairedStopHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = PairedStopHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_PairedStopHandler

// @f4 0x140f898f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_PerformActivationHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PerformActivationHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_PerformActivationHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = PerformActivationHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_PerformActivationHandler

// @f4 0x140f89950  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_PickNewIdleHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PickNewIdleHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_PickNewIdleHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = PickNewIdleHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_PickNewIdleHandler

// @f4 0x140f899b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_PipboyBootSequenceHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PipboyBootSequenceHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_PipboyBootSequenceHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = PipboyBootSequenceHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_PipboyBootSequenceHandler

// @f4 0x140f89a10  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_PitchOverrideEndHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PitchOverrideEndHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_PitchOverrideEndHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = PitchOverrideEndHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_PitchOverrideEndHandler

// @f4 0x140f89a70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_PitchOverrideStartHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PitchOverrideStartHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_PitchOverrideStartHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = PitchOverrideStartHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_PitchOverrideStartHandler

// @f4 0x140f89ad0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_PlayerBedEnterHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PlayerBedEnterHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_PlayerBedEnterHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = PlayerBedEnterHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_PlayerBedEnterHandler

// @f4 0x140f89b30  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_PlayerChairEnterHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PlayerChairEnterHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_PlayerChairEnterHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = PlayerChairEnterHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_PlayerChairEnterHandler

// @f4 0x140f89b90  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_PlayerFastEquipSoundHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PlayerFastEquipSoundHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_PlayerFastEquipSoundHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = PlayerFastEquipSoundHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_PlayerFastEquipSoundHandler

// @f4 0x140f89bf0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_PlayerFurnitureExitHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PlayerFurnitureExitHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_PlayerFurnitureExitHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = PlayerFurnitureExitHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_PlayerFurnitureExitHandler

// @f4 0x140f89c50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_PlayerSightedStateChangeHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PlayerSightedStateChangeHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_PlayerSightedStateChangeHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = PlayerSightedStateChangeHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_PlayerSightedStateChangeHandler

// @f4 0x140f89cb0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_PlayerSneakStateChangeHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PlayerSneakStateChangeHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_PlayerSneakStateChangeHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = PlayerSneakStateChangeHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_PlayerSneakStateChangeHandler

// @f4 0x140f89d10  bssystem/bstcreatefactory.h:110
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PlayerTerminalEnterHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_PlayerTerminalEnterHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = PlayerTerminalEnterHandler_vftable;
        return obj;
    }
    return nullptr;
}

// @f4 0x140f89d70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_RagdollAndGetUpHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t RagdollAndGetUpHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_RagdollAndGetUpHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = RagdollAndGetUpHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_RagdollAndGetUpHandler

// @f4 0x140f89dd0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_RagdollStartHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t RagdollStartHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_RagdollStartHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = RagdollStartHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_RagdollStartHandler

// @f4 0x140f89e30  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_ReadyStateChangeHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ReadyStateChangeHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_ReadyStateChangeHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = ReadyStateChangeHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_ReadyStateChangeHandler

// @f4 0x140f89e90  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_RecoilStopHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t RecoilStopHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_RecoilStopHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = RecoilStopHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_RecoilStopHandler

// @f4 0x140f89ef0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_ReevaluateGraphStateHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ReevaluateGraphStateHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_ReevaluateGraphStateHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = ReevaluateGraphStateHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_ReevaluateGraphStateHandler

// @f4 0x140f89f50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_RelaxedStateChangeHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t RelaxedStateChangeHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_RelaxedStateChangeHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = RelaxedStateChangeHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_RelaxedStateChangeHandler

// @f4 0x140f89fb0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_ReloadCompleteHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ReloadCompleteHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_ReloadCompleteHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = ReloadCompleteHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_ReloadCompleteHandler

// @f4 0x140f8a010  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_ReloadStateChangeHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ReloadStateChangeHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_ReloadStateChangeHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = ReloadStateChangeHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_ReloadStateChangeHandler

// @f4 0x140f8a070  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_RemoveRagdollHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t RemoveRagdollHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_RemoveRagdollHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = RemoveRagdollHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_RemoveRagdollHandler

// @f4 0x140f8a0d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_RightHandSpellCastHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t RightHandSpellCastHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_RightHandSpellCastHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = RightHandSpellCastHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_RightHandSpellCastHandler

// @f4 0x140f8a130  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_RightHandSpellFireHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t RightHandSpellFireHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_RightHandSpellFireHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = RightHandSpellFireHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_RightHandSpellFireHandler

// @f4 0x140f8a190  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_SandManKillHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t SandManKillHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_SandManKillHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = SandManKillHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_SandManKillHandler

// @f4 0x140f8a1f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_SightedStateChangeHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t SightedStateChangeHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_SightedStateChangeHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = SightedStateChangeHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_SightedStateChangeHandler

// @f4 0x140f8a250  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_SneakStateChangeHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t SneakStateChangeHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_SneakStateChangeHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = SneakStateChangeHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_SneakStateChangeHandler

// @f4 0x140f8a2b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_StaggeredStopHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t StaggeredStopHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_StaggeredStopHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = StaggeredStopHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_StaggeredStopHandler

// @f4 0x140f8a310  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_StartFloatingHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t StartFloatingHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_StartFloatingHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = StartFloatingHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_StartFloatingHandler

// @f4 0x140f8a370  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_StartPCapVoiceHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t StartPCapVoiceHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_StartPCapVoiceHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = StartPCapVoiceHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_StartPCapVoiceHandler

// @f4 0x140f8a3d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_StopFloatingHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t StopFloatingHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_StopFloatingHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = StopFloatingHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_StopFloatingHandler

// @f4 0x140f8a430  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_StopMountCameraHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t StopMountCameraHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_StopMountCameraHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = StopMountCameraHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_StopMountCameraHandler

// @f4 0x140f8a490  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_SyncDeferDeathHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t SyncDeferDeathHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_SyncDeferDeathHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = SyncDeferDeathHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_SyncDeferDeathHandler

// @f4 0x140f8a4f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_SyncEarlyExitHandler {
// BSTDerivedCreator<SyncEarlyExitHandler,IHandlerFunctor<Actor,BSFixedString>>::Create  // src: PDB 1.10.155
// Allocates a SyncEarlyExitHandler and sets its reference count and vtable.

extern int MemoryManager_Instance_uiinitFence;     // MemoryManager init fence
extern char MemoryManager_Instance_cbuffer[];  // MemoryManager instance buffer
extern void* SyncEarlyExitHandler_vftable;   // SyncEarlyExitHandler vftable

void MemoryManager_UpdateInitState(char* buffer, int* fence);  // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(char* buffer, unsigned int size, void* a3, bool a4);  // MemoryManager::Allocate  // src: PDB 1.10.155

struct Handler
{
    void* vftable;
    int uiRefCount;
};

void* BSTDerivedCreator_Create_SyncEarlyExitHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Handler* result = (Handler*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x10u, nullptr, false);
    if (result != nullptr)
    {
        result->uiRefCount = 0;
        result->vftable = &SyncEarlyExitHandler_vftable;
        return result;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_SyncEarlyExitHandler

// @f4 0x140f8a550  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_UncullBoneHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t UncullBoneHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_UncullBoneHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = UncullBoneHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_UncullBoneHandler

// @f4 0x140f8a5b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_UncullFurnitureBoneHandler {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class UncullFurnitureBoneHandler {
public:
    virtual ~UncullFurnitureBoneHandler();
    UncullFurnitureBoneHandler() : referenceCount(0) {}

private:
    uint32_t referenceCount;
};

UncullFurnitureBoneHandler* BSTDerivedCreator_Create_UncullFurnitureBoneHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(UncullFurnitureBoneHandler), 0, false);
    if (storage)
        return new (storage) UncullFurnitureBoneHandler;
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_UncullFurnitureBoneHandler

// @f4 0x140f8a610  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_UncullWeaponsHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t UncullWeaponsHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_UncullWeaponsHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = UncullWeaponsHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_UncullWeaponsHandler

// @f4 0x140f8a670  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_UpdateSightedHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t UpdateSightedHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_UpdateSightedHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = UpdateSightedHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_UpdateSightedHandler

// @f4 0x140f8a6d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_UseStealthBoyHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t UseStealthBoyHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_UseStealthBoyHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = UseStealthBoyHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_UseStealthBoyHandler

// @f4 0x140f8a730  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_UseStimpakHandler {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* UseStimpakHandler_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct UseStimpakHandler
{
    const void* vtable;
    uint32_t state;

    UseStimpakHandler()
    {
        state = 0;
        vtable = UseStimpakHandler_vftable;
    }
};

UseStimpakHandler* BSTDerivedCreator_Create_UseStimpakHandler()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(UseStimpakHandler), 0, false);
    return new (storage) UseStimpakHandler;
}
}   // namespace ns_BSTDerivedCreator_Create_UseStimpakHandler

// @f4 0x140f8a790  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_VoiceSpellCastHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t VoiceSpellCastHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_VoiceSpellCastHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = VoiceSpellCastHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_VoiceSpellCastHandler

// @f4 0x140f8a7f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_VoiceSpellFireHandler {
// A voice-spell handler created through the type's factory.  src: RTTI (class key)
class VoiceSpellFireHandler {
public:
    VoiceSpellFireHandler();
    virtual void destroy();

    uint32_t flags;   // 0x08
};

inline VoiceSpellFireHandler::VoiceSpellFireHandler() : flags(0) {}

extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* heap, const void* level);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, uint32_t flags);

// Allocates a block from the engine heap (the debug check reports an unexpected heap state first).  src: reasoned name
inline void* AllocBlock(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

// Factory entry for the voice-spell fire handler.  src: RTTI (??_7VoiceSpellFireHandler@@6B@)
VoiceSpellFireHandler* createFireHandler()
{
    VoiceSpellFireHandler* handler = (VoiceSpellFireHandler*)AllocBlock(sizeof(VoiceSpellFireHandler));
    if (handler) {
        ::new (handler) VoiceSpellFireHandler();
        return handler;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_VoiceSpellFireHandler

// @f4 0x140f8a850  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_WeaponAttachHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t WeaponAttachHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_WeaponAttachHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = WeaponAttachHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_WeaponAttachHandler

// @f4 0x140f8a8b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_WeaponBeginDrawHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t WeaponBeginDrawHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_WeaponBeginDrawHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = WeaponBeginDrawHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_WeaponBeginDrawHandler

// @f4 0x140f8a910  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_WeaponBeginSheatheHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t WeaponBeginSheatheHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_WeaponBeginSheatheHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = WeaponBeginSheatheHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_WeaponBeginSheatheHandler

// @f4 0x140f8a970  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_WeaponDetachHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t WeaponDetachHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_WeaponDetachHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = WeaponDetachHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_WeaponDetachHandler

// @f4 0x140f8a9d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_WeaponDrawHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t WeaponDrawHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_WeaponDrawHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = WeaponDrawHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_WeaponDrawHandler

// @f4 0x140f8aa30  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_WeaponFireHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t WeaponFireHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_WeaponFireHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = WeaponFireHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_WeaponFireHandler

// @f4 0x140f8aa90  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_WeaponSheatheHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t WeaponSheatheHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_WeaponSheatheHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = WeaponSheatheHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_WeaponSheatheHandler

// @f4 0x140f8aaf0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_WeaponSwingHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t WeaponSwingHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_WeaponSwingHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = WeaponSwingHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_WeaponSwingHandler

// @f4 0x140f8ab50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_ZeroPitchHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ZeroPitchHandler_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_ZeroPitchHandler(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = ZeroPitchHandler_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_ZeroPitchHandler

// @f4 0x140f8abb0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_ActionActivateDoneHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ActionActivateDoneHandler;

class Actor;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_ActionActivateDoneHandler

// @f4 0x140f8abd0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AddRagdollHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AddRagdollHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AddRagdollHandler

// @f4 0x140f8abf0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AlertStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AlertStateChangeHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AlertStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AlertStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AlertStateChangeHandler

// @f4 0x140f8ac10  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AllowRotationHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AllowRotationHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AllowRotationHandler

// @f4 0x140f8ac30  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AnimatedCameraDeltaStartHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AnimatedCameraDeltaStartHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AnimatedCameraDeltaStartHandler

// @f4 0x140f8ac50  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AnimatedCameraEndHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AnimatedCameraEndHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AnimatedCameraEndHandler

// @f4 0x140f8ac70  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AnimatedCameraStartHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AnimatedCameraStartHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AnimatedCameraStartHandler

// @f4 0x140f8ac90  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AnimationDrivenHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AnimationDrivenHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AnimationDrivenHandler

// @f4 0x140f8acb0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AnimationObjectDrawHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AnimationObjectDrawHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AnimationObjectDrawHandler

// @f4 0x140f8acd0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AnimationObjectLoadHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AnimationObjectLoadHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AnimationObjectLoadHandler

// @f4 0x140f8acf0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AnticipateAttackHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AnticipateAttackHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AnticipateAttackHandler

// @f4 0x140f8ad10  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_ArrowAttachHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class ArrowAttachHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_ArrowAttachHandler
