// Functions of game/ai/animation/AnimationEventHandlers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ScatterEntry.h"
#include "types/BGSSoundDescriptorForm.h"
#include "enums/GUN_STATE.h"

// @f4 0x140f8ad30  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_ArrowDetachHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class ArrowDetachHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_ArrowDetachHandler

// @f4 0x140f8ad50  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AttachReferenceHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AttachReferenceHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AttachReferenceHandler

// @f4 0x140f8ad70  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AttackStateChangeHandler0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler0;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AttackStateChangeHandler0

// @f4 0x140f8ad90  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AttackStateChangeHandler1 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler1;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AttackStateChangeHandler1

// @f4 0x140f8adb0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AttackStateChangeHandler2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler2;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AttackStateChangeHandler2

// @f4 0x140f8add0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AttackStateChangeHandler3 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler3;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AttackStateChangeHandler3

// @f4 0x140f8adf0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AttackStateChangeHandler4 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler4;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AttackStateChangeHandler4

// @f4 0x140f8ae10  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AttackStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AttackStateChangeHandler

// @f4 0x140f8ae30  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AttackStopHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AttackStopHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AttackStopHandler

// @f4 0x140f8ae50  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AttackWinEndHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AttackWinEndHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AttackWinEndHandler

// @f4 0x140f8ae70  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AttackWinStartHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AttackWinStartHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AttackWinStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AttackWinStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AttackWinStartHandler

// @f4 0x140f8ae90  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AwakeSoundFadeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundFadeHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AwakeSoundFadeHandler

// @f4 0x140f8aeb0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AwakeSoundPauseHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundPauseHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AwakeSoundPauseHandler

// @f4 0x140f8aed0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AwakeSoundResumeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundResumeHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AwakeSoundResumeHandler

// @f4 0x140f8aef0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_AwakeSoundStopHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundStopHandler;

class BSFixedString;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_AwakeSoundStopHandler

// @f4 0x140f8af10  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_BedEnterHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BedEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BedEnterHandler

// @f4 0x140f8af30  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_BedFurnitureExitHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BedFurnitureExitHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BedFurnitureExitHandler

// @f4 0x140f8af50  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_BowDrawnHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowDrawnHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BowDrawnHandler

// @f4 0x140f8af70  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_BowReleaseHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowReleaseHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BowReleaseHandler

// @f4 0x140f8af90  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_BowZoomStartHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowZoomStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BowZoomStartHandler

// @f4 0x140f8afb0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_BowZoomStopHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowZoomStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BowZoomStopHandler

// @f4 0x140f8afd0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CameraOverrideStartHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CameraOverrideStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CameraOverrideStartHandler

// @f4 0x140f8aff0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CameraOverrideStopHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CameraOverrideStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CameraOverrideStopHandler

// @f4 0x140f8b010  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CameraShakeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CameraShakeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CameraShakeHandler

// @f4 0x140f8b030  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_ChairEnterHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ChairEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_ChairEnterHandler

// @f4 0x140f8b050  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_ChairFurnitureExitHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ChairFurnitureExitHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_ChairFurnitureExitHandler

// @f4 0x140f8b070  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CullFurnitureBoneHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CullFurnitureBoneHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CullFurnitureBoneHandler

// @f4 0x140f8b090  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CullWeaponsHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CullWeaponsHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CullWeaponsHandler

// @f4 0x140f8b0b0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_DeathEmoteHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DeathEmoteHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_DeathEmoteHandler

// @f4 0x140f8b0d0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_DeathStopHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DeathStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_DeathStopHandler

// @f4 0x140f8b0f0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_DesyncInteractionHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DesyncInteractionHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_DesyncInteractionHandler

// @f4 0x140f8b110  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_DisableCharacterBumperHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DisableCharacterBumperHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_DisableCharacterBumperHandler

// @f4 0x140f8b130  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_DisableCharacterPitchHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DisableCharacterPitchHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_DisableCharacterPitchHandler

// @f4 0x140f8b150  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_DisableCollisionHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DisableCollisionHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_DisableCollisionHandler

// @f4 0x140f8b170  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_DoNotInterruptAnimationHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DoNotInterruptAnimationHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_DoNotInterruptAnimationHandler

// @f4 0x140f8b190  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_EjectShellCasingHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EjectShellCasingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_EjectShellCasingHandler

// @f4 0x140f8b1b0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_EnableCharacterBumperHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EnableCharacterBumperHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_EnableCharacterBumperHandler

// @f4 0x140f8b1d0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_EnableCharacterPitchHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EnableCharacterPitchHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_EnableCharacterPitchHandler

// @f4 0x140f8b1f0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_EnableCollisionHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EnableCollisionHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_EnableCollisionHandler

// @f4 0x140f8b210  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_EndSummonAnimationHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EndSummonAnimationHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_EndSummonAnimationHandler

// @f4 0x140f8b230  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_FaceEmotionalIdleHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FaceEmotionalIdleHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_FaceEmotionalIdleHandler

// @f4 0x140f8b250  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_FlightActionEndHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_FlightActionEndHandler

// @f4 0x140f8b270  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_FlightActionEntryEndHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionEntryEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_FlightActionEntryEndHandler

// @f4 0x140f8b290  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_FlightActionGrabHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionGrabHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_FlightActionGrabHandler

// @f4 0x140f8b2b0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_FlightActionHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_FlightActionHandler

// @f4 0x140f8b2d0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_FlightActionReleaseHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionReleaseHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_FlightActionReleaseHandler

// @f4 0x140f8b2f0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_FlightCrashLandStartHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightCrashLandStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_FlightCrashLandStartHandler

// @f4 0x140f8b310  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_FlightCruisingHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightCruisingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightCruisingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightCruisingHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_FlightCruisingHandler

// @f4 0x140f8b330  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_FlightHoveringHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightHoveringHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightHoveringHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightHoveringHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_FlightHoveringHandler

// @f4 0x140f8b350  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_FlightLandEndHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightLandEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_FlightLandEndHandler

// @f4 0x140f8b370  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_FlightLandHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightLandHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_FlightLandHandler

// @f4 0x140f8b390  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_FlightLandingHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightLandingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_FlightLandingHandler

// @f4 0x140f8b3b0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_FlightPerchingHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightPerchingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_FlightPerchingHandler

// @f4 0x140f8b3d0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_FlightTakeOffHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightTakeOffHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_FlightTakeOffHandler

// @f4 0x140f8b3f0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_GetUpEndHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class GetUpEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_GetUpEndHandler

// @f4 0x140f8b410  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_GetUpStartHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class GetUpStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<GetUpStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<GetUpStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_GetUpStartHandler

// @f4 0x140f8b430  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_GunDownStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class GunDownStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<GunDownStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<GunDownStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_GunDownStateChangeHandler

// @f4 0x140f8b450  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_HeadTrackingOffHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HeadTrackingOffHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_HeadTrackingOffHandler

// @f4 0x140f8b470  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_HeadTrackingOnHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HeadTrackingOnHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_HeadTrackingOnHandler

// @f4 0x140f8b490  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_HeadTrackingRotationOffHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HeadTrackingRotationOffHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<HeadTrackingRotationOffHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<HeadTrackingRotationOffHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_HeadTrackingRotationOffHandler

// @f4 0x140f8b4b0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_HeadTrackingRotationOnHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HeadTrackingRotationOnHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_HeadTrackingRotationOnHandler

// @f4 0x140f8b4d0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_HitFrameHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HitFrameHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_HitFrameHandler

// @f4 0x140f8b4f0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_HolotapeLoadedHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HolotapeLoadedHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_HolotapeLoadedHandler

// @f4 0x140f8b510  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_IdleDialogueEnterHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class IdleDialogueEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_IdleDialogueEnterHandler

// @f4 0x140f8b530  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_IdleDialogueExitHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class IdleDialogueExitHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<IdleDialogueExitHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<IdleDialogueExitHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_IdleDialogueExitHandler

// @f4 0x140f8b550  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_IdleFlavorHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class IdleFlavorHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_IdleFlavorHandler

// @f4 0x140f8b570  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_InterruptCastHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class InterruptCastHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_InterruptCastHandler

// @f4 0x140f8b590  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_JumpAnimEventHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class JumpAnimEventHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_JumpAnimEventHandler

// @f4 0x140f8b5b0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_KillActorHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class KillActorHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_KillActorHandler

// @f4 0x140f8b5d0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_KillMoveEndHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class KillMoveEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<KillMoveEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<KillMoveEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_KillMoveEndHandler

// @f4 0x140f8b5f0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_KillMoveStartHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class KillMoveStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_KillMoveStartHandler

// @f4 0x140f8b610  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_KnockdownHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class KnockdownHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_KnockdownHandler

// @f4 0x140f8b630  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_KnockdownTargetHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class KnockdownTargetHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_KnockdownTargetHandler

// @f4 0x140f8b650  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_LeftHandSpellCastHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class LeftHandSpellCastHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_LeftHandSpellCastHandler

// @f4 0x140f8b670  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_LeftHandSpellFireHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class LeftHandSpellFireHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_LeftHandSpellFireHandler

// @f4 0x140f8b690  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_LoopingActivateHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class LoopingActivateHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_LoopingActivateHandler

// @f4 0x140f8b6b0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_MotionDrivenHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class MotionDrivenHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MotionDrivenHandler

// @f4 0x140f8b6d0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_MountDismountEndHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class MountDismountEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MountDismountEndHandler

// @f4 0x140f8b6f0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_NPCAttachHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class NPCAttachHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<NPCAttachHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<NPCAttachHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_NPCAttachHandler

// @f4 0x140f8b710  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_NPCDetachHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class NPCDetachHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_NPCDetachHandler

// @f4 0x140f8b730  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_PairedAttackDialogueHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PairedAttackDialogueHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_PairedAttackDialogueHandler

// @f4 0x140f8b750  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_PairedStopHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PairedStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_PairedStopHandler

// @f4 0x140f8b770  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_PerformActivationHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PerformActivationHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_PerformActivationHandler

// @f4 0x140f8b790  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_PickNewIdleHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PickNewIdleHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_PickNewIdleHandler

// @f4 0x140f8b7b0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_PipboyBootSequenceHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PipboyBootSequenceHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_PipboyBootSequenceHandler

// @f4 0x140f8b7d0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_PitchOverrideEndHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PitchOverrideEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_PitchOverrideEndHandler

// @f4 0x140f8b7f0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_PitchOverrideStartHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PitchOverrideStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_PitchOverrideStartHandler

// @f4 0x140f8b810  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_PlayerBedEnterHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerBedEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_PlayerBedEnterHandler

// @f4 0x140f8b830  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_PlayerChairEnterHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerChairEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_PlayerChairEnterHandler

// @f4 0x140f8b850  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_PlayerFastEquipSoundHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerFastEquipSoundHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_PlayerFastEquipSoundHandler

// @f4 0x140f8b870  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_PlayerFurnitureExitHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerFurnitureExitHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_PlayerFurnitureExitHandler

// @f4 0x140f8b890  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_PlayerSightedStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerSightedStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_PlayerSightedStateChangeHandler

// @f4 0x140f8b8b0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_PlayerSneakStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerSneakStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_PlayerSneakStateChangeHandler

// @f4 0x140f8b8d0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_PlayerTerminalEnterHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerTerminalEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_PlayerTerminalEnterHandler

// @f4 0x140f8b8f0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_RagdollAndGetUpHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RagdollAndGetUpHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_RagdollAndGetUpHandler

// @f4 0x140f8b910  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_RagdollStartHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RagdollStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_RagdollStartHandler

// @f4 0x140f8b930  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_ReadyStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReadyStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_ReadyStateChangeHandler

// @f4 0x140f8b950  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_RecoilStopHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RecoilStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_RecoilStopHandler

// @f4 0x140f8b970  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_ReevaluateGraphStateHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReevaluateGraphStateHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_ReevaluateGraphStateHandler

// @f4 0x140f8b990  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_RelaxedStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RelaxedStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_RelaxedStateChangeHandler

// @f4 0x140f8b9b0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_ReloadCompleteHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReloadCompleteHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_ReloadCompleteHandler

// @f4 0x140f8b9d0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_ReloadStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReloadStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_ReloadStateChangeHandler

// @f4 0x140f8b9f0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_RemoveRagdollHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RemoveRagdollHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_RemoveRagdollHandler

// @f4 0x140f8ba10  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_RightHandSpellCastHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RightHandSpellCastHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_RightHandSpellCastHandler

// @f4 0x140f8ba30  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_RightHandSpellFireHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RightHandSpellFireHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_RightHandSpellFireHandler

// @f4 0x140f8ba50  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_SandManKillHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SandManKillHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_SandManKillHandler

// @f4 0x140f8ba70  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_SightedStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SightedStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_SightedStateChangeHandler

// @f4 0x140f8ba90  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_SneakStateChangeHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SneakStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_SneakStateChangeHandler

// @f4 0x140f8bab0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_StaggeredStopHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StaggeredStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_StaggeredStopHandler

// @f4 0x140f8bad0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_StartFloatingHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StartFloatingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<StartFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<StartFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_StartFloatingHandler

// @f4 0x140f8baf0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_StartPCapVoiceHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StartPCapVoiceHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_StartPCapVoiceHandler

// @f4 0x140f8bb10  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_StopFloatingHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StopFloatingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_StopFloatingHandler

// @f4 0x140f8bb30  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_StopMountCameraHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StopMountCameraHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_StopMountCameraHandler

// @f4 0x140f8bb50  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_SyncDeferDeathHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SyncDeferDeathHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_SyncDeferDeathHandler

// @f4 0x140f8bb70  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_SyncEarlyExitHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SyncEarlyExitHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<SyncEarlyExitHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<SyncEarlyExitHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_SyncEarlyExitHandler

// @f4 0x140f8bb90  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_UncullBoneHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UncullBoneHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_UncullBoneHandler

// @f4 0x140f8bbb0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_UncullFurnitureBoneHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UncullFurnitureBoneHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<UncullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<UncullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_UncullFurnitureBoneHandler

// @f4 0x140f8bbd0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_UncullWeaponsHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UncullWeaponsHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_UncullWeaponsHandler

// @f4 0x140f8bbf0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_UpdateSightedHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UpdateSightedHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<UpdateSightedHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<UpdateSightedHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_UpdateSightedHandler

// @f4 0x140f8bc10  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_UseStealthBoyHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UseStealthBoyHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_UseStealthBoyHandler

// @f4 0x140f8bc30  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_UseStimpakHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UseStimpakHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_UseStimpakHandler

// @f4 0x140f8bc50  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_VoiceSpellCastHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class VoiceSpellCastHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_VoiceSpellCastHandler

// @f4 0x140f8bc70  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_VoiceSpellFireHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class VoiceSpellFireHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_VoiceSpellFireHandler

// @f4 0x140f8bc90  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_WeaponAttachHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponAttachHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_WeaponAttachHandler

// @f4 0x140f8bcb0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_WeaponBeginDrawHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponBeginDrawHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_WeaponBeginDrawHandler

// @f4 0x140f8bcd0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_WeaponBeginSheatheHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponBeginSheatheHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_WeaponBeginSheatheHandler

// @f4 0x140f8bcf0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_WeaponDetachHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponDetachHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_WeaponDetachHandler

// @f4 0x140f8bd10  bssystem/bstcreatefactory.h:111
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponDrawHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}

// @f4 0x140f8bd30  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_WeaponFireHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponFireHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponFireHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponFireHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_WeaponFireHandler

// @f4 0x140f8bd50  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_WeaponSheatheHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponSheatheHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_WeaponSheatheHandler

// @f4 0x140f8bd70  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_WeaponSwingHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponSwingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponSwingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponSwingHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_WeaponSwingHandler

// @f4 0x140f8bd90  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_ZeroPitchHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ZeroPitchHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;


// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_ZeroPitchHandler

// @f4 0x140f8bdb0  shared/tesforms/objects/TESObjectWEAP.h:671
namespace ns_TESObjectWEAP_GetEquipSound {
struct TESObjectWEAP
{
    uint8_t unk00[0x1d0];
    BGSSoundDescriptorForm* WeaponData_pEquipSound;
};

struct InstanceData
{
    uint8_t unk00[0x38];
    void* pEquipSound;
};

extern "C" void* TESObjectWEAP_GetEquipSound(const TESObjectWEAP* self, InstanceData* apData)
{
    if (apData != nullptr)
    {
        return apData->pEquipSound;
    }

    return self->WeaponData_pEquipSound;
}
}   // namespace ns_TESObjectWEAP_GetEquipSound

// @f4 0x140f8bdd0  shared/tesforms/objects/TESObjectWEAP.h:681
namespace ns_TESObjectWEAP_GetFastEquipSound {
struct TESObjectWEAP
{
    uint8_t unk00[0x1e0];
    BGSSoundDescriptorForm* WeaponData_pFastEquipSound;
};

struct InstanceData
{
    uint8_t unk00[0x48];
    void* pFastEquipSound;
};

extern "C" void* TESObjectWEAP_GetFastEquipSound(const TESObjectWEAP* self, InstanceData* apData)
{
    if (apData != nullptr)
    {
        return apData->pFastEquipSound;
    }

    return self->WeaponData_pFastEquipSound;
}
}   // namespace ns_TESObjectWEAP_GetFastEquipSound

// @f4 0x140f8bdf0  game/interface/PipboyManager.h:97
// PipboyManager_GetItemAnimOnClose: qword field getter at far offset 0x1b0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long PipboyManager_GetItemAnimOnClose(void* self) { return *(long long*)((char*)self + 0x1b0); }

// @f4 0x140f8be00  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSFixedString, IBSTCreator<IHandlerFunctor<Actor,BSFixedString>>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IHandlerFunctor<Actor,BSFixedString>>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* GetNewEntry(BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* entries)
{
    BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x140f8bee0  shared/ai/ActorValue.h:204
namespace ns_ActorValue_QBOW_SPEED_BONUS {
struct Ret {
    char m_pad_0x0[0x68];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QBOW_SPEED_BONUS() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x68); }
}   // namespace ns_ActorValue_QBOW_SPEED_BONUS

// @f4 0x140f8bf70  shared/ai/ActorValue.h:260
namespace ns_ActorValue_QSHOUT_RECOVERY_MULT {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot220() {
    return BSTSingletonImplicit_ActorValue_QInstance()[68];
}
}   // namespace ns_ActorValue_QSHOUT_RECOVERY_MULT

// @f4 0x140f8bfa0  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_IHandlerFunctor {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_IHandlerFunctor(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_IHandlerFunctor_256(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_IHandlerFunctor(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_IHandlerFunctor_256(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_IHandlerFunctor

// @f4 0x140f8bfc0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_IHandlerFunctor_256 {
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_IHandlerFunctor_256(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x1818);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x100;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x1818) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers_2(self, *reinterpret_cast<void**>(base + 0x1818), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_IHandlerFunctor_256

// @f4 0x140f8c080  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_IHandlerFunctor_256(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IHandlerFunctor_256(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers_2

// @f4 0x140f8c1d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers_2 {

struct FixedScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    ScatterEntry storage[256];
    ScatterEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers(FixedScatterTable* table, ScatterEntry* entries, uint32_t hash, void** key, void* value, bool* result);
void BSTScatterTableBase_Rehash_IHandlerFunctor_256(FixedScatterTable* table);

// Inserts key/value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_IHandlerFunctor_256(FixedScatterTable* table, void** aKey, void* aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers(table, table->entries, keyHash, aKey, aValue, &result))
    {
        BSTScatterTableBase_Rehash_IHandlerFunctor_256(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationEventHandlers_2

// @f4 0x140f8c2a0  game/ai/ActorState.h:130
extern "C" void ActorState_SetGunState(void* self, uint32_t size, uint8_t flag);

extern "C" void ActorState_SetReloading(void* self, uint8_t flag)
{
    uint8_t saved = flag;
    ActorState_SetGunState(self, GUN_STATE_RELOADING, flag);
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Func)(void*, uint8_t);
    Func fn = reinterpret_cast<Func>(vtable[0x130 / 8]);
    fn(self, saved);
}

// @f4 0x142ab34a0  game/ai/combat/CombatEvent.inl:23
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatMotionStateChangeEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatMotionStateChangeEvent_uiEventID_AnimationEventHandlers()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatMotionStateChangeEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}

// @f4 0x142ab34c0  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers();

void init_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers

// @f4 0x142ab34d0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AnimationEventHandlers {
extern float DEG_1_AnimationEventHandlers;
extern float DEG_15_AnimationEventHandlers;

// Derives one global setting from another at startup.
void init_DEG_15_AnimationEventHandlers()
{
    DEG_15_AnimationEventHandlers = DEG_1_AnimationEventHandlers * 15.0f;
}
}   // namespace ns_init_DEG_15_AnimationEventHandlers

// @f4 0x142ab34f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AnimationEventHandlers {
extern float DEG_TO_RAD_AnimationEventHandlers;
extern float DEG_1_AnimationEventHandlers;

void init_DEG_1_AnimationEventHandlers()
{
    DEG_1_AnimationEventHandlers = DEG_TO_RAD_AnimationEventHandlers;
}
}   // namespace ns_init_DEG_1_AnimationEventHandlers

// @f4 0x142ab3510  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AnimationEventHandlers[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationEventHandlers()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AnimationEventHandlers, 0);
}

// @f4 0x142ab3520  game/ai/animation/AnimationEventHandlers.cpp:142
namespace ns_init_FlavorIdleFilterIndexStrSC {
class BSFixedString;

extern BSFixedString FlavorIdleFilterIndexStrSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_FlavorIdleFilterIndexStrSC();

// src: The initializer's string literal supplies the name.
void InitializeIFlavorIdleFilterIndexFixedString()
{
    BSFixedString_ctor_char(&FlavorIdleFilterIndexStrSC, "iFlavorIdleFilterIndex");
    atexit_atonexit(atexit_FlavorIdleFilterIndexStrSC);
}
}   // namespace ns_init_FlavorIdleFilterIndexStrSC

// @f4 0x142ab3550  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_AnimationEventHandlers {
extern float fHk2BSScaleSC_AnimationEventHandlers;
extern float fBS2HkScaleSC_AnimationEventHandlers;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_AnimationEventHandlers()
{
    fBS2HkScaleSC_AnimationEventHandlers = 1.0f / fHk2BSScaleSC_AnimationEventHandlers;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AnimationEventHandlers

// @f4 0x142ab35e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AnimationEventHandlers {
extern float DEG_15_AnimationEventHandlers;
extern float fMaxAngleToConsiderForwardC_AnimationEventHandlers;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AnimationEventHandlers()
{
    fMaxAngleToConsiderForwardC_AnimationEventHandlers = DEG_15_AnimationEventHandlers;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AnimationEventHandlers

// @f4 0x142ab3600  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationEventHandlers {
extern float DEG_15_AnimationEventHandlers;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationEventHandlers;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationEventHandlers()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationEventHandlers = DEG_15_AnimationEventHandlers;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationEventHandlers

// @f4 0x142ab3620  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_AnimationEventHandlers {
extern float DEG_1_AnimationEventHandlers;
extern float fSmallAngleS_AnimationEventHandlers;

void init_Movement_Constants_fSmallAngleS_AnimationEventHandlers()
{
    fSmallAngleS_AnimationEventHandlers = DEG_1_AnimationEventHandlers;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AnimationEventHandlers

// @f4 0x142ab3640  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AnimationEventHandlers {
extern float DEG_1_AnimationEventHandlers;
extern float fSmallAngleSpeedS_AnimationEventHandlers;

void init_Movement_Constants_fSmallAngleSpeedS_AnimationEventHandlers()
{
    fSmallAngleSpeedS_AnimationEventHandlers = DEG_1_AnimationEventHandlers;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AnimationEventHandlers

// @f4 0x142ab36c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_AnimationEventHandlers {
extern float fBS2HkScaleSC_AnimationEventHandlers;
extern float vBS2HkScaleSC_AnimationEventHandlers;
extern float vBS2HkScaleSC_m128_f32_1_AnimationEventHandlers;
extern float vBS2HkScaleSC_m128_f32_2_AnimationEventHandlers;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_AnimationEventHandlers()
{
    vBS2HkScaleSC_AnimationEventHandlers = fBS2HkScaleSC_AnimationEventHandlers;
    vBS2HkScaleSC_m128_f32_1_AnimationEventHandlers = fBS2HkScaleSC_AnimationEventHandlers;
    vBS2HkScaleSC_m128_f32_2_AnimationEventHandlers = fBS2HkScaleSC_AnimationEventHandlers;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AnimationEventHandlers

// @f4 0x142ab36f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_AnimationEventHandlers {
extern float fHk2BSScaleSC_AnimationEventHandlers;
extern float vHk2BSScaleSC_AnimationEventHandlers;
extern float vHk2BSScaleSC_m128_f32_1_AnimationEventHandlers;
extern float vHk2BSScaleSC_m128_f32_2_AnimationEventHandlers;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_AnimationEventHandlers()
{
    vHk2BSScaleSC_AnimationEventHandlers = fHk2BSScaleSC_AnimationEventHandlers;
    vHk2BSScaleSC_m128_f32_1_AnimationEventHandlers = fHk2BSScaleSC_AnimationEventHandlers;
    vHk2BSScaleSC_m128_f32_2_AnimationEventHandlers = fHk2BSScaleSC_AnimationEventHandlers;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AnimationEventHandlers

// @f4 0x142be7300
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142be73e0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_AnimationEventHandlers;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_AnimationEventHandlers); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_AnimationEventHandlers

// @f4 0x142be73f0
namespace ns_atexit_FlavorIdleFilterIndexStrSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FlavorIdleFilterIndexStrSC;
void BSFixedString_dtor(void *object);

void atexit_FlavorIdleFilterIndexStrSC() { BSFixedString_dtor(&FlavorIdleFilterIndexStrSC); }
}   // namespace ns_atexit_FlavorIdleFilterIndexStrSC

// @f4 0x142be7400
namespace ns_atexit_AnimationEventHandlers_InitSDM_PlayerSightedStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* PlayerSightedStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_PlayerSightedStateChangeHandler()
{
    PlayerSightedStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_PlayerSightedStateChangeHandler

// @f4 0x142be7410
namespace ns_atexit_AnimationEventHandlers_InitSDM_alertStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* alertStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_alertStateChangeHandler()
{
    alertStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_alertStateChangeHandler

// @f4 0x142be7420
namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* attackStateChangeHandler0;

void atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler0()
{
    attackStateChangeHandler0 = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler0

// @f4 0x142be7430
namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler1 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* attackStateChangeHandler1;

void atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler1()
{
    attackStateChangeHandler1 = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler1

// @f4 0x142be7440
namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler2 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* attackStateChangeHandler2;

void atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler2()
{
    attackStateChangeHandler2 = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler2

// @f4 0x142be7450
namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler3 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* attackStateChangeHandler3;

void atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler3()
{
    attackStateChangeHandler3 = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler3

// @f4 0x142be7460
namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler4 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* attackStateChangeHandler4;

void atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler4()
{
    attackStateChangeHandler4 = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler4

// @f4 0x142be7470
namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* attackStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler()
{
    attackStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_attackStateChangeHandler

// @f4 0x142be74c0
namespace ns_atexit_AnimationEventHandlers_InitSDM_gunDownStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* gunDownStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_gunDownStateChangeHandler()
{
    gunDownStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_gunDownStateChangeHandler

// @f4 0x142be74d0
namespace ns_atexit_AnimationEventHandlers_InitSDM_playerSneakStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* playerSneakStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_playerSneakStateChangeHandler()
{
    playerSneakStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_playerSneakStateChangeHandler

// @f4 0x142be74e0
namespace ns_atexit_AnimationEventHandlers_InitSDM_readyStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* readyStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_readyStateChangeHandler()
{
    readyStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_readyStateChangeHandler

// @f4 0x142be74f0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerActionActivateDoneHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerActionActivateDoneHandler;

void atexit_AnimationEventHandlers_InitSDM_registerActionActivateDoneHandler()
{
    registerActionActivateDoneHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerActionActivateDoneHandler

// @f4 0x142be7500
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAddRagdollHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAddRagdollHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAddRagdollHandler()
{
    registerAddRagdollHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAddRagdollHandler

// @f4 0x142be7510
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAllowRotationHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAllowRotationHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAllowRotationHandler()
{
    registerAllowRotationHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAllowRotationHandler

// @f4 0x142be7520
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraDeltaStartHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAnimatedCameraDeltaStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraDeltaStartHandler()
{
    registerAnimatedCameraDeltaStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraDeltaStartHandler

// @f4 0x142be7530
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraEndHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAnimatedCameraEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraEndHandler()
{
    registerAnimatedCameraEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraEndHandler

// @f4 0x142be7540
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraStartHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAnimatedCameraStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraStartHandler()
{
    registerAnimatedCameraStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimatedCameraStartHandler

// @f4 0x142be7550
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimationDrivenHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAnimationDrivenHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAnimationDrivenHandler()
{
    registerAnimationDrivenHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimationDrivenHandler

// @f4 0x142be7560
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimationObjectDrawHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAnimationObjectDrawHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAnimationObjectDrawHandler()
{
    registerAnimationObjectDrawHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimationObjectDrawHandler

// @f4 0x142be7570
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimationObjectLoadHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAnimationObjectLoadHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAnimationObjectLoadHandler()
{
    registerAnimationObjectLoadHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnimationObjectLoadHandler

// @f4 0x142be7580
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnticipateAttackHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAnticipateAttackHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAnticipateAttackHandler()
{
    registerAnticipateAttackHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAnticipateAttackHandler

// @f4 0x142be7590
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerArrowAttachHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerArrowAttachHandler;

void atexit_AnimationEventHandlers_InitSDM_registerArrowAttachHandler()
{
    registerArrowAttachHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerArrowAttachHandler

// @f4 0x142be75a0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerArrowDetachHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerArrowDetachHandler;

void atexit_AnimationEventHandlers_InitSDM_registerArrowDetachHandler()
{
    registerArrowDetachHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerArrowDetachHandler

// @f4 0x142be75b0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttachReferenceHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAttachReferenceHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAttachReferenceHandler()
{
    registerAttachReferenceHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttachReferenceHandler

// @f4 0x142be75c0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttackStopHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAttackStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAttackStopHandler()
{
    registerAttackStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttackStopHandler

// @f4 0x142be75d0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttackWinEndHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAttackWinEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAttackWinEndHandler()
{
    registerAttackWinEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttackWinEndHandler

// @f4 0x142be75e0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttackWinStartHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAttackWinStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAttackWinStartHandler()
{
    registerAttackWinStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAttackWinStartHandler

// @f4 0x142be75f0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundFadeHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAwakeSoundFadeHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundFadeHandler()
{
    registerAwakeSoundFadeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundFadeHandler

// @f4 0x142be7600
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundPauseHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAwakeSoundPauseHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundPauseHandler()
{
    registerAwakeSoundPauseHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundPauseHandler

// @f4 0x142be7610
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundResumeHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAwakeSoundResumeHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundResumeHandler()
{
    registerAwakeSoundResumeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundResumeHandler

// @f4 0x142be7620
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundStopHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerAwakeSoundStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundStopHandler()
{
    registerAwakeSoundStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerAwakeSoundStopHandler

// @f4 0x142be7630
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBedEnterHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerBedEnterHandler;

void atexit_AnimationEventHandlers_InitSDM_registerBedEnterHandler()
{
    registerBedEnterHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBedEnterHandler

// @f4 0x142be7640
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBedFurnitureExitHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerBedFurnitureExitHandler;

void atexit_AnimationEventHandlers_InitSDM_registerBedFurnitureExitHandler()
{
    registerBedFurnitureExitHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBedFurnitureExitHandler

// @f4 0x142be7650
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowDrawnHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerBowDrawnHandler;

void atexit_AnimationEventHandlers_InitSDM_registerBowDrawnHandler()
{
    registerBowDrawnHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowDrawnHandler

// @f4 0x142be7660
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowReleaseHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerBowReleaseHandler;

void atexit_AnimationEventHandlers_InitSDM_registerBowReleaseHandler()
{
    registerBowReleaseHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowReleaseHandler

// @f4 0x142be7670
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowZoomStartHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerBowZoomStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerBowZoomStartHandler()
{
    registerBowZoomStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowZoomStartHandler

// @f4 0x142be7680
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowZoomStopHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerBowZoomStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerBowZoomStopHandler()
{
    registerBowZoomStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerBowZoomStopHandler

// @f4 0x142be7690
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCameraOverrideStartHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerCameraOverrideStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerCameraOverrideStartHandler()
{
    registerCameraOverrideStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCameraOverrideStartHandler

// @f4 0x142be76a0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCameraOverrideStopHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerCameraOverrideStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerCameraOverrideStopHandler()
{
    registerCameraOverrideStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCameraOverrideStopHandler

// @f4 0x142be76b0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCameraShakeHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerCameraShakeHandler;

void atexit_AnimationEventHandlers_InitSDM_registerCameraShakeHandler()
{
    registerCameraShakeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCameraShakeHandler

// @f4 0x142be76c0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerChairEnterHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerChairEnterHandler;

void atexit_AnimationEventHandlers_InitSDM_registerChairEnterHandler()
{
    registerChairEnterHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerChairEnterHandler

// @f4 0x142be76d0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerChairFurnitureExitHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerChairFurnitureExitHandler;

void atexit_AnimationEventHandlers_InitSDM_registerChairFurnitureExitHandler()
{
    registerChairFurnitureExitHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerChairFurnitureExitHandler

// @f4 0x142be76e0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCullFurnitureBoneHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerCullFurnitureBoneHandler;

void atexit_AnimationEventHandlers_InitSDM_registerCullFurnitureBoneHandler()
{
    registerCullFurnitureBoneHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCullFurnitureBoneHandler

// @f4 0x142be76f0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCullWeaponsHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerCullWeaponsHandler;

void atexit_AnimationEventHandlers_InitSDM_registerCullWeaponsHandler()
{
    registerCullWeaponsHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerCullWeaponsHandler

// @f4 0x142be7700
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDeathEmoteHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDeathEmoteHandler;

void atexit_AnimationEventHandlers_InitSDM_registerDeathEmoteHandler()
{
    registerDeathEmoteHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDeathEmoteHandler

// @f4 0x142be7710
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDeathStopHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDeathStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerDeathStopHandler()
{
    registerDeathStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDeathStopHandler

// @f4 0x142be7720
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDesyncInteractionHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDesyncInteractionHandler;

void atexit_AnimationEventHandlers_InitSDM_registerDesyncInteractionHandler()
{
    registerDesyncInteractionHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDesyncInteractionHandler

// @f4 0x142be7730
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDialogueExitHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDialogueExitHandler;

void atexit_AnimationEventHandlers_InitSDM_registerDialogueExitHandler()
{
    registerDialogueExitHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDialogueExitHandler

// @f4 0x142be7740
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDisableCharacterBumperHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDisableCharacterBumperHandler;

void atexit_AnimationEventHandlers_InitSDM_registerDisableCharacterBumperHandler()
{
    registerDisableCharacterBumperHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDisableCharacterBumperHandler

// @f4 0x142be7750
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDisableCharacterPitchHandlerr {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDisableCharacterPitchHandlerr;

void atexit_AnimationEventHandlers_InitSDM_registerDisableCharacterPitchHandlerr()
{
    registerDisableCharacterPitchHandlerr = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDisableCharacterPitchHandlerr

// @f4 0x142be7760
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDisableCollisionHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDisableCollisionHandler;

void atexit_AnimationEventHandlers_InitSDM_registerDisableCollisionHandler()
{
    registerDisableCollisionHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDisableCollisionHandler

// @f4 0x142be7770
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDoNotInterruptAnimationHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerDoNotInterruptAnimationHandler;

void atexit_AnimationEventHandlers_InitSDM_registerDoNotInterruptAnimationHandler()
{
    registerDoNotInterruptAnimationHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerDoNotInterruptAnimationHandler

// @f4 0x142be7780
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEjectShellCasingHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerEjectShellCasingHandler;

void atexit_AnimationEventHandlers_InitSDM_registerEjectShellCasingHandler()
{
    registerEjectShellCasingHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEjectShellCasingHandler

// @f4 0x142be7790
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEnableCharacterBumperHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerEnableCharacterBumperHandler;

void atexit_AnimationEventHandlers_InitSDM_registerEnableCharacterBumperHandler()
{
    registerEnableCharacterBumperHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEnableCharacterBumperHandler

// @f4 0x142be77a0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEnableCharacterPitchHandlerr {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerEnableCharacterPitchHandlerr;

void atexit_AnimationEventHandlers_InitSDM_registerEnableCharacterPitchHandlerr()
{
    registerEnableCharacterPitchHandlerr = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEnableCharacterPitchHandlerr

// @f4 0x142be77b0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEnableCollisionHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerEnableCollisionHandler;

void atexit_AnimationEventHandlers_InitSDM_registerEnableCollisionHandler()
{
    registerEnableCollisionHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEnableCollisionHandler

// @f4 0x142be77c0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEndSummonAnimationHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerEndSummonAnimationHandler;

void atexit_AnimationEventHandlers_InitSDM_registerEndSummonAnimationHandler()
{
    registerEndSummonAnimationHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerEndSummonAnimationHandler

// @f4 0x142be77d0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFaceEmotionalIdleHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFaceEmotionalIdleHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFaceEmotionalIdleHandler()
{
    registerFaceEmotionalIdleHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFaceEmotionalIdleHandler

// @f4 0x142be77e0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionEndHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightActionEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightActionEndHandler()
{
    registerFlightActionEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionEndHandler

// @f4 0x142be77f0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionEntryEndHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightActionEntryEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightActionEntryEndHandler()
{
    registerFlightActionEntryEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionEntryEndHandler

// @f4 0x142be7800
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionGrabHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightActionGrabHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightActionGrabHandler()
{
    registerFlightActionGrabHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionGrabHandler

// @f4 0x142be7810
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightActionHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightActionHandler()
{
    registerFlightActionHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionHandler

// @f4 0x142be7820
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionReleaseHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightActionReleaseHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightActionReleaseHandler()
{
    registerFlightActionReleaseHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightActionReleaseHandler

// @f4 0x142be7830
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightCrashLandStartHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightCrashLandStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightCrashLandStartHandler()
{
    registerFlightCrashLandStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightCrashLandStartHandler

// @f4 0x142be7840
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightCruisingHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightCruisingHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightCruisingHandler()
{
    registerFlightCruisingHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightCruisingHandler

// @f4 0x142be7850
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightHoveringHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightHoveringHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightHoveringHandler()
{
    registerFlightHoveringHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightHoveringHandler

// @f4 0x142be7860
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightLandEndHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightLandEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightLandEndHandler()
{
    registerFlightLandEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightLandEndHandler

// @f4 0x142be7870
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightLandHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightLandHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightLandHandler()
{
    registerFlightLandHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightLandHandler

// @f4 0x142be7880
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightLandingHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightLandingHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightLandingHandler()
{
    registerFlightLandingHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightLandingHandler

// @f4 0x142be7890
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightPerchingHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightPerchingHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightPerchingHandler()
{
    registerFlightPerchingHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightPerchingHandler

// @f4 0x142be78a0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightTakeOffHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerFlightTakeOffHandler;

void atexit_AnimationEventHandlers_InitSDM_registerFlightTakeOffHandler()
{
    registerFlightTakeOffHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerFlightTakeOffHandler

// @f4 0x142be78b0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerGetUpEndHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerGetUpEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerGetUpEndHandler()
{
    registerGetUpEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerGetUpEndHandler

// @f4 0x142be78c0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerGetUpStartHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerGetUpStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerGetUpStartHandler()
{
    registerGetUpStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerGetUpStartHandler

// @f4 0x142be78d0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingOffHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerHeadTrackingOffHandler;

void atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingOffHandler()
{
    registerHeadTrackingOffHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingOffHandler

// @f4 0x142be78e0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingOnHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerHeadTrackingOnHandler;

void atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingOnHandler()
{
    registerHeadTrackingOnHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingOnHandler

// @f4 0x142be78f0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingRotationOffHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerHeadTrackingRotationOffHandler;

void atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingRotationOffHandler()
{
    registerHeadTrackingRotationOffHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingRotationOffHandler

// @f4 0x142be7900
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingRotationOnHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerHeadTrackingRotationOnHandler;

void atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingRotationOnHandler()
{
    registerHeadTrackingRotationOnHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHeadTrackingRotationOnHandler

// @f4 0x142be7910
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHitFrameHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerHitFrameHandler;

void atexit_AnimationEventHandlers_InitSDM_registerHitFrameHandler()
{
    registerHitFrameHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHitFrameHandler

// @f4 0x142be7920
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHolotapeLoadedHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerHolotapeLoadedHandler;

void atexit_AnimationEventHandlers_InitSDM_registerHolotapeLoadedHandler()
{
    registerHolotapeLoadedHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerHolotapeLoadedHandler

// @f4 0x142be7930
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerIdleDialogueEnterHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerIdleDialogueEnterHandler;

void atexit_AnimationEventHandlers_InitSDM_registerIdleDialogueEnterHandler()
{
    registerIdleDialogueEnterHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerIdleDialogueEnterHandler

// @f4 0x142be7940
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerIdleFlavorHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerIdleFlavorHandler;

void atexit_AnimationEventHandlers_InitSDM_registerIdleFlavorHandler()
{
    registerIdleFlavorHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerIdleFlavorHandler

// @f4 0x142be7950
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerInterruptCastHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerInterruptCastHandler;

void atexit_AnimationEventHandlers_InitSDM_registerInterruptCastHandler()
{
    registerInterruptCastHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerInterruptCastHandler

// @f4 0x142be7960
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerJumpHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerJumpHandler;

void atexit_AnimationEventHandlers_InitSDM_registerJumpHandler()
{
    registerJumpHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerJumpHandler

// @f4 0x142be7970
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKillActorHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerKillActorHandler;

void atexit_AnimationEventHandlers_InitSDM_registerKillActorHandler()
{
    registerKillActorHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKillActorHandler

// @f4 0x142be7980
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKillMoveEndHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerKillMoveEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerKillMoveEndHandler()
{
    registerKillMoveEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKillMoveEndHandler

// @f4 0x142be7990
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKillMoveStartHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerKillMoveStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerKillMoveStartHandler()
{
    registerKillMoveStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKillMoveStartHandler

// @f4 0x142be79a0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKnockdownHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerKnockdownHandler;

void atexit_AnimationEventHandlers_InitSDM_registerKnockdownHandler()
{
    registerKnockdownHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKnockdownHandler

// @f4 0x142be79b0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKnockdownTargetHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerKnockdownTargetHandler;

void atexit_AnimationEventHandlers_InitSDM_registerKnockdownTargetHandler()
{
    registerKnockdownTargetHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerKnockdownTargetHandler

// @f4 0x142be79c0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerLeftHandSpellCastHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerLeftHandSpellCastHandler;

void atexit_AnimationEventHandlers_InitSDM_registerLeftHandSpellCastHandler()
{
    registerLeftHandSpellCastHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerLeftHandSpellCastHandler

// @f4 0x142be79d0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerLeftHandSpellFireHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerLeftHandSpellFireHandler;

void atexit_AnimationEventHandlers_InitSDM_registerLeftHandSpellFireHandler()
{
    registerLeftHandSpellFireHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerLeftHandSpellFireHandler

// @f4 0x142be79e0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerLoopingActivateHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerLoopingActivateHandler;

void atexit_AnimationEventHandlers_InitSDM_registerLoopingActivateHandler()
{
    registerLoopingActivateHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerLoopingActivateHandler

// @f4 0x142be79f0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerMotionDrivenHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerMotionDrivenHandler;

void atexit_AnimationEventHandlers_InitSDM_registerMotionDrivenHandler()
{
    registerMotionDrivenHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerMotionDrivenHandler

// @f4 0x142be7a00
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerMountDismountEndHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerMountDismountEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerMountDismountEndHandler()
{
    registerMountDismountEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerMountDismountEndHandler

// @f4 0x142be7a10
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerNPCAttachHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerNPCAttachHandler;

void atexit_AnimationEventHandlers_InitSDM_registerNPCAttachHandler()
{
    registerNPCAttachHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerNPCAttachHandler

// @f4 0x142be7a20
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerNPCDetachHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerNPCDetachHandler;

void atexit_AnimationEventHandlers_InitSDM_registerNPCDetachHandler()
{
    registerNPCDetachHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerNPCDetachHandler

// @f4 0x142be7a30
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPairedAttackDialogueHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPairedAttackDialogueHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPairedAttackDialogueHandler()
{
    registerPairedAttackDialogueHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPairedAttackDialogueHandler

// @f4 0x142be7a40
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPairedStopHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPairedStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPairedStopHandler()
{
    registerPairedStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPairedStopHandler

// @f4 0x142be7a50
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPerformActivationHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPerformActivationHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPerformActivationHandler()
{
    registerPerformActivationHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPerformActivationHandler

// @f4 0x142be7a60
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPickNewIdleHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPickNewIdleHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPickNewIdleHandler()
{
    registerPickNewIdleHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPickNewIdleHandler

// @f4 0x142be7a70
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPipboyBootSequenceHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPipboyBootSequenceHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPipboyBootSequenceHandler()
{
    registerPipboyBootSequenceHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPipboyBootSequenceHandler

// @f4 0x142be7a80
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPitchOverrideEndHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPitchOverrideEndHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPitchOverrideEndHandler()
{
    registerPitchOverrideEndHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPitchOverrideEndHandler

// @f4 0x142be7a90
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPitchOverrideStartHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPitchOverrideStartHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPitchOverrideStartHandler()
{
    registerPitchOverrideStartHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPitchOverrideStartHandler

// @f4 0x142be7aa0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerBedEnterHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPlayerBedEnterHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPlayerBedEnterHandler()
{
    registerPlayerBedEnterHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerBedEnterHandler

// @f4 0x142be7ab0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerChairEnterHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPlayerChairEnterHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPlayerChairEnterHandler()
{
    registerPlayerChairEnterHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerChairEnterHandler

// @f4 0x142be7ac0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPlayerFastEquipSoundHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPlayerFastEquipSoundHandler()
{
    registerPlayerFastEquipSoundHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}

// @f4 0x142be7ad0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerFurnitureExitHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPlayerFurnitureExitHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPlayerFurnitureExitHandler()
{
    registerPlayerFurnitureExitHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerFurnitureExitHandler

// @f4 0x142be7ae0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerTerminalEnterHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerPlayerTerminalEnterHandler;

void atexit_AnimationEventHandlers_InitSDM_registerPlayerTerminalEnterHandler()
{
    registerPlayerTerminalEnterHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerPlayerTerminalEnterHandler

// @f4 0x142be7af0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRagdollAndGetUpHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerRagdollAndGetUpHandler;

void atexit_AnimationEventHandlers_InitSDM_registerRagdollAndGetUpHandler()
{
    registerRagdollAndGetUpHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRagdollAndGetUpHandler

// @f4 0x142be7b00
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRecoilStopHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerRecoilStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerRecoilStopHandler()
{
    registerRecoilStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRecoilStopHandler

// @f4 0x142be7b10
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerReevaluateGraphStateHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerReevaluateGraphStateHandler;

void atexit_AnimationEventHandlers_InitSDM_registerReevaluateGraphStateHandler()
{
    registerReevaluateGraphStateHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerReevaluateGraphStateHandler

// @f4 0x142be7b20
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRemCharConHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerRemCharConHandler;

void atexit_AnimationEventHandlers_InitSDM_registerRemCharConHandler()
{
    registerRemCharConHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRemCharConHandler

// @f4 0x142be7b30
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRemRagdollHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerRemRagdollHandler;

void atexit_AnimationEventHandlers_InitSDM_registerRemRagdollHandler()
{
    registerRemRagdollHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRemRagdollHandler

// @f4 0x142be7b40
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRightHandSpellCastHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerRightHandSpellCastHandler;

void atexit_AnimationEventHandlers_InitSDM_registerRightHandSpellCastHandler()
{
    registerRightHandSpellCastHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRightHandSpellCastHandler

// @f4 0x142be7b50
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRightHandSpellFireHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerRightHandSpellFireHandler;

void atexit_AnimationEventHandlers_InitSDM_registerRightHandSpellFireHandler()
{
    registerRightHandSpellFireHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerRightHandSpellFireHandler

// @f4 0x142be7b60
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerSandManKillHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerSandManKillHandler;

void atexit_AnimationEventHandlers_InitSDM_registerSandManKillHandler()
{
    registerSandManKillHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerSandManKillHandler

// @f4 0x142be7b70
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStaggeredStopHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerStaggeredStopHandler;

void atexit_AnimationEventHandlers_InitSDM_registerStaggeredStopHandler()
{
    registerStaggeredStopHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStaggeredStopHandler

// @f4 0x142be7b80
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStartFloatingHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerStartFloatingHandler;

void atexit_AnimationEventHandlers_InitSDM_registerStartFloatingHandler()
{
    registerStartFloatingHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStartFloatingHandler

// @f4 0x142be7b90
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStartPCapVoiceHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerStartPCapVoiceHandler;

void atexit_AnimationEventHandlers_InitSDM_registerStartPCapVoiceHandler()
{
    registerStartPCapVoiceHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStartPCapVoiceHandler

// @f4 0x142be7ba0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStopFloatingHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerStopFloatingHandler;

void atexit_AnimationEventHandlers_InitSDM_registerStopFloatingHandler()
{
    registerStopFloatingHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStopFloatingHandler

// @f4 0x142be7bb0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStopMountCameraHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerStopMountCameraHandler;

void atexit_AnimationEventHandlers_InitSDM_registerStopMountCameraHandler()
{
    registerStopMountCameraHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerStopMountCameraHandler

// @f4 0x142be7bc0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerSyncDeferDeathHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerSyncDeferDeathHandler;

void atexit_AnimationEventHandlers_InitSDM_registerSyncDeferDeathHandler()
{
    registerSyncDeferDeathHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerSyncDeferDeathHandler

// @f4 0x142be7bd0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerSyncEarlyExitHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerSyncEarlyExitHandler;

void atexit_AnimationEventHandlers_InitSDM_registerSyncEarlyExitHandler()
{
    registerSyncEarlyExitHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerSyncEarlyExitHandler

// @f4 0x142be7be0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUncullBoneHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerUncullBoneHandler;

void atexit_AnimationEventHandlers_InitSDM_registerUncullBoneHandler()
{
    registerUncullBoneHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUncullBoneHandler

// @f4 0x142be7bf0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUncullFurnitureBoneHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerUncullFurnitureBoneHandler;

void atexit_AnimationEventHandlers_InitSDM_registerUncullFurnitureBoneHandler()
{
    registerUncullFurnitureBoneHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUncullFurnitureBoneHandler

// @f4 0x142be7c00
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUncullWeaponsHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerUncullWeaponsHandler;

void atexit_AnimationEventHandlers_InitSDM_registerUncullWeaponsHandler()
{
    registerUncullWeaponsHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUncullWeaponsHandler

// @f4 0x142be7c10
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUpdateSightedHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerUpdateSightedHandler;

void atexit_AnimationEventHandlers_InitSDM_registerUpdateSightedHandler()
{
    registerUpdateSightedHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUpdateSightedHandler

// @f4 0x142be7c20
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUseStealthBoyHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerUseStealthBoyHandler;

void atexit_AnimationEventHandlers_InitSDM_registerUseStealthBoyHandler()
{
    registerUseStealthBoyHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUseStealthBoyHandler

// @f4 0x142be7c30
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUseStimpakHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerUseStimpakHandler;

void atexit_AnimationEventHandlers_InitSDM_registerUseStimpakHandler()
{
    registerUseStimpakHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerUseStimpakHandler

// @f4 0x142be7c40
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerVoiceSpellCastHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerVoiceSpellCastHandler;

void atexit_AnimationEventHandlers_InitSDM_registerVoiceSpellCastHandler()
{
    registerVoiceSpellCastHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerVoiceSpellCastHandler

// @f4 0x142be7c50
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerVoiceSpellFireHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerVoiceSpellFireHandler;

void atexit_AnimationEventHandlers_InitSDM_registerVoiceSpellFireHandler()
{
    registerVoiceSpellFireHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerVoiceSpellFireHandler

// @f4 0x142be7c60
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponAttachHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerWeaponAttachHandler;

void atexit_AnimationEventHandlers_InitSDM_registerWeaponAttachHandler()
{
    registerWeaponAttachHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponAttachHandler

// @f4 0x142be7c70
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponBeginDrawHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerWeaponBeginDrawHandler;

void atexit_AnimationEventHandlers_InitSDM_registerWeaponBeginDrawHandler()
{
    registerWeaponBeginDrawHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponBeginDrawHandler

// @f4 0x142be7c80
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponBeginSheatheHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerWeaponBeginSheatheHandler;

void atexit_AnimationEventHandlers_InitSDM_registerWeaponBeginSheatheHandler()
{
    registerWeaponBeginSheatheHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponBeginSheatheHandler

// @f4 0x142be7c90
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponDetachHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerWeaponDetachHandler;

void atexit_AnimationEventHandlers_InitSDM_registerWeaponDetachHandler()
{
    registerWeaponDetachHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponDetachHandler

// @f4 0x142be7ca0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponDrawHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerWeaponDrawHandler;

void atexit_AnimationEventHandlers_InitSDM_registerWeaponDrawHandler()
{
    registerWeaponDrawHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponDrawHandler

// @f4 0x142be7cb0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponSheatheHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerWeaponSheatheHandler;

void atexit_AnimationEventHandlers_InitSDM_registerWeaponSheatheHandler()
{
    registerWeaponSheatheHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponSheatheHandler

// @f4 0x142be7cc0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponSwingHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerWeaponSwingHandler;

void atexit_AnimationEventHandlers_InitSDM_registerWeaponSwingHandler()
{
    registerWeaponSwingHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerWeaponSwingHandler

// @f4 0x142be7cd0
namespace ns_atexit_AnimationEventHandlers_InitSDM_registerZeroPitchHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* registerZeroPitchHandler;

void atexit_AnimationEventHandlers_InitSDM_registerZeroPitchHandler()
{
    registerZeroPitchHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_registerZeroPitchHandler

// @f4 0x142be7ce0
namespace ns_atexit_AnimationEventHandlers_InitSDM_relaxedStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* relaxedStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_relaxedStateChangeHandler()
{
    relaxedStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_relaxedStateChangeHandler

// @f4 0x142be7cf0
namespace ns_atexit_AnimationEventHandlers_InitSDM_reloadCompleteHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* reloadCompleteHandler;

void atexit_AnimationEventHandlers_InitSDM_reloadCompleteHandler()
{
    reloadCompleteHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_reloadCompleteHandler

// @f4 0x142be7d00
namespace ns_atexit_AnimationEventHandlers_InitSDM_reloadStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* reloadStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_reloadStateChangeHandler()
{
    reloadStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_reloadStateChangeHandler

// @f4 0x142be7d50
namespace ns_atexit_AnimationEventHandlers_InitSDM_sightedStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* sightedStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_sightedStateChangeHandler()
{
    sightedStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_sightedStateChangeHandler

// @f4 0x142be7d60
namespace ns_atexit_AnimationEventHandlers_InitSDM_sneakStateChangeHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* sneakStateChangeHandler;

void atexit_AnimationEventHandlers_InitSDM_sneakStateChangeHandler()
{
    sneakStateChangeHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_sneakStateChangeHandler

// @f4 0x142be7d70
namespace ns_atexit_AnimationEventHandlers_InitSDM_weaponFireHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
extern void* weaponFireHandler;

void atexit_AnimationEventHandlers_InitSDM_weaponFireHandler()
{
    weaponFireHandler = &IBSTCreator_IHandlerFunctor_Actor_BSFixedString_vftable;
}
}   // namespace ns_atexit_AnimationEventHandlers_InitSDM_weaponFireHandler
