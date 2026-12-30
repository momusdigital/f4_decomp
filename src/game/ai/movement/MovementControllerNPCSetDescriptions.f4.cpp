// Functions of game/ai/movement/MovementControllerNPCSetDescriptions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "shared/BSTSmallArrayHeapAllocatorCore.h"

// @f4 0x140f31840  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:213
namespace ns_ActiveSetForMotionDrivenFlightActorDescription_ctor {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 4>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown_StringArray {
public:
    Unknown_StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[4];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(bool abValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(bool abValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown_StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown_DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown_DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown_DescriptionArray {
public:
    Unknown_DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown_DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown_DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown_DescriptionArray<8> Arbiters;
    Unknown_DescriptionArray<32> Agents;
};

class ActiveSetForMotionDrivenFlightActorDescription;

extern ActiveSetForMotionDrivenFlightActorDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenFlightActorDescription;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentStorePlannerOutput {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementAgentPathFollowerFlight {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentAngleGain {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentDirectionPassThrough {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of an actor in motion-driven flight.  src: PC_PDB_2019 ActiveSetForMotionDrivenFlightActorDescription
class ActiveSetForMotionDrivenFlightActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForMotionDrivenFlightActorDescription> {
public:
    ActiveSetForMotionDrivenFlightActorDescription();

    char HandlerInitBuffer[256];
};

template <>
inline BSTSingletonExplicit<ActiveSetForMotionDrivenFlightActorDescription>::BSTSingletonExplicit()
{
    BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenFlightActorDescription = static_cast<ActiveSetForMotionDrivenFlightActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f31840
ActiveSetForMotionDrivenFlightActorDescription::ActiveSetForMotionDrivenFlightActorDescription()
{
    Unknown_StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentStorePlannerOutput::QClassAgentType());
    handlerAgentOrder.Add(MovementAgentPathFollowerFlight::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentAngleGain::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentDirectionPassThrough::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentAngleGain::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentDirectionPassThrough::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementAgentPathFollowerFlight::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentStorePlannerOutput::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace ns_ActiveSetForMotionDrivenFlightActorDescription_ctor

// @f4 0x140f32aa0  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:338
namespace ns_ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_ctor {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 3>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown_StringArray {
public:
    Unknown_StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[3];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown_StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// Writes one 32-bit value.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteValue(BSPathingStreamWrite& arStream, uint32_t auiValue)
{
    return arStream.DoWrite(auiValue);
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown_DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown_DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown_DescriptionArray {
public:
    Unknown_DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown_DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown_DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown_DescriptionArray<8> Arbiters;
    Unknown_DescriptionArray<32> Agents;
};

class ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription;

extern ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentPlayerControls {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentPlayerControlsActionTrigger {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentGraphDrivenAnimationDriven {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementStateTweener {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementTweenerAgentTargetPosAndVel {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of a graph-driven, animation-driven actor with player controls.
// src: PC_PDB_2019 ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription
class ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription> {
public:
    ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription();

    char HandlerInitBuffer[256];
    char PlayerControlsInitBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription>::BSTSingletonExplicit()
{
    BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription = static_cast<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription*>(this);
}

// src: PC_PDB_2019 0x140f32aa0
ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription::ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription()
{
    Unknown_StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControls::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PlayerControlsInitBuffer, sizeof(PlayerControlsInitBuffer));
        WriteValue(stream, 2u);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementTweenerAgentTargetPosAndVel::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControls::QClassAgentType(), MovementStateTweener::QClassAgentType(), PlayerControlsInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType(), MovementStateTweener::QClassAgentType(), EmptyInitBuffer);
    AddAgent(MovementStateTweener::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_ctor

// @f4 0x140f32e70  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:365
namespace ns_ActiveSetForNodeFollowingActorDescription_ctor {
// src: PC_PDB_2019 0x140f32e70

void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    BSTSmallArray()
    {
        this->uiAllocSize = 0;
        this->uiUsingInternalBuffer = 1;
        BSTArrayBase_ctor(this);
    }
    ~BSTSmallArray()
    {
        if (this->uiUsingInternalBuffer || this->Data.pHeap) {
            T* pItems = data();
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            reinterpret_cast<BSTSmallArrayHeapAllocatorCore*>(this)->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* data() const { return this->uiUsingInternalBuffer ? (T*)this->Data.cBuffer : (T*)this->Data.pHeap; }
    const T& operator[](uint32_t auiIndex) const { return data()[auiIndex]; }
};

template <uint32_t BufferSize>
struct MovementSmallArrayPart {
    MovementSmallArrayPart()
    {
        uiAllocSize = 0x80000000;
        BSTArrayBase_ctor(&array);
    }

    uint32_t uiAllocSize;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
    BSTArrayBase array;
};

class BSPathingStreamWrite {
public:
    virtual bool WriteString(const BSFixedString& arValue) = 0;
    virtual bool WriteFloat(float afValue) = 0;
    virtual bool WriteSlot2() = 0;
    virtual bool WriteSlot3() = 0;
    virtual bool WriteUInt32(uint32_t auiValue) = 0;

    template <class T>
    bool Write(const T& arValue);
};

namespace BSPathingStream {
template <class T>
struct Trait;

template <class T, uint32_t N>
struct Trait<BSTSmallArray<T, N> > {
    static bool Write(BSPathingStreamWrite& arStream, const BSTSmallArray<T, N>& arArray)
    {
        uint32_t uiCount = arArray.size;
        arStream.WriteUInt32(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i)
            arStream.WriteString(arArray[i]);
        return true;
    }
};
}

template <class T>
bool BSPathingStreamWrite::Write(const T& arValue)
{
    return BSPathingStream::Trait<T>::Write(*this, arValue);
}

class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiSize) : pBuffer(apBuffer), pCurrent(apBuffer), uiSize(auiSize) {}

    virtual bool WriteString(const BSFixedString& arValue);
    virtual bool WriteFloat(float afValue);
    virtual bool WriteSlot2();
    virtual bool WriteSlot3();
    virtual bool WriteUInt32(uint32_t auiValue);

    char* pBuffer;
    char* pCurrent;
    uint32_t uiSize;
};

class MovementPathManagerArbiter { public: static const BSFixedString& QClassArbiterType(); };
class MovementPlannerArbiter { public: static const BSFixedString& QClassArbiterType(); };
class MovementHandlerArbiter { public: static const BSFixedString& QClassArbiterType(); };
class MovementPostUpdateArbiter { public: static const BSFixedString& QClassArbiterType(); };
class MovementTweenerArbiter { public: static const BSFixedString& QClassArbiterType(); };
class MovementTweenerAgentNodeFollower { public: static const BSFixedString& QClassAgentType(); };

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arType, const BSFixedString& arName, const char (&arInitData)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arType, const BSFixedString& arName, const char (&arInitData)[N]);

    MovementSmallArrayPart<0x100> Arbiters;
    MovementSmallArrayPart<0x400> Agents;
};

class ActiveSetForNodeFollowingActorDescription;
extern ActiveSetForNodeFollowingActorDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForNodeFollowingActorDescription;

template <class T>
class BSTSingletonExplicit {
public:
    BSTSingletonExplicit() { BSTSingletonExplicit_pInstanceS_ActiveSetForNodeFollowingActorDescription = static_cast<T*>(this); }
};

class ActiveSetForNodeFollowingActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForNodeFollowingActorDescription> {
public:
    ActiveSetForNodeFollowingActorDescription();

    char HandlerInitBuffer[256];
};

ActiveSetForNodeFollowingActorDescription::ActiveSetForNodeFollowingActorDescription()
{
    BSTSmallArray<BSFixedString, 1> handlerAgentOrder;
    BSPathingStreamSimpleBufferWrite(HandlerInitBuffer, sizeof(HandlerInitBuffer)).Write(handlerAgentOrder);
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, HandlerInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementTweenerAgentNodeFollower::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace ns_ActiveSetForNodeFollowingActorDescription_ctor

// @f4 0x140f33090  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:382
namespace ns_ActiveSetForDirectControlActorDescription_ctor {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 1>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown_StringArray {
public:
    Unknown_StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    void* pData;
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown_StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}
// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown_DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown_DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown_DescriptionArray {
public:
    Unknown_DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown_DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown_DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown_DescriptionArray<8> Arbiters;
    Unknown_DescriptionArray<32> Agents;
};

class ActiveSetForDirectControlActorDescription;

extern ActiveSetForDirectControlActorDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForDirectControlActorDescription;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentDirectControl {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of an actor under direct control.  src: PC_PDB_2019 ActiveSetForDirectControlActorDescription
class ActiveSetForDirectControlActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForDirectControlActorDescription> {
public:
    ActiveSetForDirectControlActorDescription();

    char HandlerInitBuffer[256];
};

template <>
inline BSTSingletonExplicit<ActiveSetForDirectControlActorDescription>::BSTSingletonExplicit()
{
    BSTSingletonExplicit_pInstanceS_ActiveSetForDirectControlActorDescription = static_cast<ActiveSetForDirectControlActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f33090
ActiveSetForDirectControlActorDescription::ActiveSetForDirectControlActorDescription()
{
    Unknown_StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentDirectControl::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentDirectControl::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace ns_ActiveSetForDirectControlActorDescription_ctor

// @f4 0x140f33750  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:427
namespace ns_ActiveSetForMotionDrivenControlsActorDescription_ctor {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 2>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown_StringArray {
public:
    Unknown_StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[2];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown_StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// Writes one 32-bit value.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteValue(BSPathingStreamWrite& arStream, uint32_t auiValue)
{
    return arStream.DoWrite(auiValue);
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown_DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown_DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown_DescriptionArray {
public:
    Unknown_DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown_DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown_DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown_DescriptionArray<8> Arbiters;
    Unknown_DescriptionArray<32> Agents;
};

class ActiveSetForMotionDrivenControlsActorDescription;

extern ActiveSetForMotionDrivenControlsActorDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenControlsActorDescription;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentPlayerControls {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentPlayerControlsActionTrigger {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of an actor driven by motion and the player's controls.
// src: PC_PDB_2019 ActiveSetForMotionDrivenControlsActorDescription
class ActiveSetForMotionDrivenControlsActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForMotionDrivenControlsActorDescription> {
public:
    ActiveSetForMotionDrivenControlsActorDescription();

    char HandlerInitBuffer[256];
    char PlayerControlsInitBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForMotionDrivenControlsActorDescription>::BSTSingletonExplicit()
{
    BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenControlsActorDescription = static_cast<ActiveSetForMotionDrivenControlsActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f33750
ActiveSetForMotionDrivenControlsActorDescription::ActiveSetForMotionDrivenControlsActorDescription()
{
    Unknown_StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControls::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PlayerControlsInitBuffer, sizeof(PlayerControlsInitBuffer));
        WriteValue(stream, 0u);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControls::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, PlayerControlsInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace ns_ActiveSetForMotionDrivenControlsActorDescription_ctor

// @f4 0x140f33a60  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:449
namespace ns_ActiveSetForMotionDrivenControlsWithTweenerActorDescription_ctor {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 2>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown_StringArray {
public:
    Unknown_StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[2];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown_StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// Writes one 32-bit value.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteValue(BSPathingStreamWrite& arStream, uint32_t auiValue)
{
    return arStream.DoWrite(auiValue);
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown_DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown_DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown_DescriptionArray {
public:
    Unknown_DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown_DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown_DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown_DescriptionArray<8> Arbiters;
    Unknown_DescriptionArray<32> Agents;
};

class ActiveSetForMotionDrivenControlsWithTweenerActorDescription;

extern ActiveSetForMotionDrivenControlsWithTweenerActorDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenControlsWithTweenerActorDescription;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentPlayerControls {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentPlayerControlsActionTrigger {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementTweenerAgentFixedDelta {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of an actor driven by motion and the player's controls, with a fixed-step tweener.
// src: PC_PDB_2019 ActiveSetForMotionDrivenControlsWithTweenerActorDescription
class ActiveSetForMotionDrivenControlsWithTweenerActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForMotionDrivenControlsWithTweenerActorDescription> {
public:
    ActiveSetForMotionDrivenControlsWithTweenerActorDescription();

    char HandlerInitBuffer[256];
    char PlayerControlsInitBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForMotionDrivenControlsWithTweenerActorDescription>::BSTSingletonExplicit()
{
    BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenControlsWithTweenerActorDescription = static_cast<ActiveSetForMotionDrivenControlsWithTweenerActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f33a60
ActiveSetForMotionDrivenControlsWithTweenerActorDescription::ActiveSetForMotionDrivenControlsWithTweenerActorDescription()
{
    Unknown_StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControls::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PlayerControlsInitBuffer, sizeof(PlayerControlsInitBuffer));
        WriteValue(stream, 0u);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControls::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, PlayerControlsInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementTweenerAgentFixedDelta::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace ns_ActiveSetForMotionDrivenControlsWithTweenerActorDescription_ctor

// @f4 0x140f349f0  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:552
namespace ns_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_ctor {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 3>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown_StringArray {
public:
    Unknown_StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[3];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown_StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// Writes one 32-bit value.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteValue(BSPathingStreamWrite& arStream, uint32_t auiValue)
{
    return arStream.DoWrite(auiValue);
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown_DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown_DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown_DescriptionArray {
public:
    Unknown_DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown_DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown_DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown_DescriptionArray<8> Arbiters;
    Unknown_DescriptionArray<32> Agents;
};

class ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

extern ActiveSetForAnimationDrivenAllowControlsRotationActorDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentPlayerControls {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentPlayerControlsActionTrigger {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentGraphDrivenAnimationDriven {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementStateTweener {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of an animation-driven actor whose rotation follows the player's controls.
// src: PC_PDB_2019 ActiveSetForAnimationDrivenAllowControlsRotationActorDescription
class ActiveSetForAnimationDrivenAllowControlsRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowControlsRotationActorDescription> {
public:
    ActiveSetForAnimationDrivenAllowControlsRotationActorDescription();

    char HandlerInitBuffer[256];
    char PlayerControlsInitBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowControlsRotationActorDescription>::BSTSingletonExplicit()
{
    BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription = static_cast<ActiveSetForAnimationDrivenAllowControlsRotationActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f349f0
ActiveSetForAnimationDrivenAllowControlsRotationActorDescription::ActiveSetForAnimationDrivenAllowControlsRotationActorDescription()
{
    Unknown_StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControls::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PlayerControlsInitBuffer, sizeof(PlayerControlsInitBuffer));
        WriteValue(stream, 1u);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementStateTweener::QClassAgentType(), HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControls::QClassAgentType(), MovementStateTweener::QClassAgentType(), PlayerControlsInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementStateTweener::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace ns_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_ctor

// @f4 0x140f34da0  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:577
namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_ctor {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 3>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown_StringArray {
public:
    Unknown_StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[3];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown_StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// Writes one 32-bit value.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteValue(BSPathingStreamWrite& arStream, uint32_t auiValue)
{
    return arStream.DoWrite(auiValue);
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown_DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown_DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown_DescriptionArray {
public:
    Unknown_DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown_DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown_DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown_DescriptionArray<8> Arbiters;
    Unknown_DescriptionArray<32> Agents;
};

class ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription;

extern ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentPlayerControls {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentPlayerControlsActionTrigger {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentGraphDrivenAnimationDriven {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementStateTweener {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of a graph-driven, animation-driven actor whose rotation follows the player's controls.
// src: PC_PDB_2019 ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription
class ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription> {
public:
    ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription();

    char HandlerInitBuffer[256];
    char PlayerControlsInitBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription>::BSTSingletonExplicit()
{
    BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription = static_cast<ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f34da0
ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription::ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription()
{
    Unknown_StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControls::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PlayerControlsInitBuffer, sizeof(PlayerControlsInitBuffer));
        WriteValue(stream, 1u);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementStateTweener::QClassAgentType(), HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControls::QClassAgentType(), MovementStateTweener::QClassAgentType(), PlayerControlsInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementStateTweener::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_ctor

// @f4 0x140f35150  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:602
namespace ns_ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_ctor {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 2>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown_StringArray {
public:
    Unknown_StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[2];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown_StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown_DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown_DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown_DescriptionArray {
public:
    Unknown_DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown_DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown_DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown_DescriptionArray<8> Arbiters;
    Unknown_DescriptionArray<32> Agents;
};

class ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription;

extern ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentDirectControl {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentGraphDrivenAnimationDriven {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementStateTweener {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of an animation-driven actor that allows direct control of its rotation.
// src: PC_PDB_2019 ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription
class ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription> {
public:
    ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription();

    char HandlerInitBuffer[256];
};

template <>
inline BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription>::BSTSingletonExplicit()
{
    BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription = static_cast<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f35150
ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription::ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription()
{
    Unknown_StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentDirectControl::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementStateTweener::QClassAgentType(), HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentDirectControl::QClassAgentType(), MovementStateTweener::QClassAgentType(), EmptyInitBuffer);
    AddAgent(MovementStateTweener::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace ns_ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_ctor

// @f4 0x140f35460  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:622
namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_ctor {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 2>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown_StringArray {
public:
    Unknown_StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[2];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown_StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown_DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown_DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown_DescriptionArray {
public:
    Unknown_DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown_DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown_DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown_DescriptionArray<8> Arbiters;
    Unknown_DescriptionArray<32> Agents;
};

class ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription;

extern ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentDirectControl {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentGraphDrivenAnimationDriven {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementStateTweener {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of a graph-driven, animation-driven actor that allows direct control of its rotation.
// src: PC_PDB_2019 ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription
class ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription> {
public:
    ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription();

    char HandlerInitBuffer[256];
};

template <>
inline BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription>::BSTSingletonExplicit()
{
    BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription = static_cast<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f35460
ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription::ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription()
{
    Unknown_StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentDirectControl::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementStateTweener::QClassAgentType(), HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentDirectControl::QClassAgentType(), MovementStateTweener::QClassAgentType(), EmptyInitBuffer);
    AddAgent(MovementStateTweener::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_ctor

// @f4 0x140f358f0  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:662
namespace ns_ActiveSetForStaticPathDescription_ctor {

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 3>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown_StringArray {
public:
    Unknown_StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[3];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(bool abValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(bool abValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown_StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// Writes one value to a pathing stream.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
template <class T>
inline bool WriteValue(BSPathingStreamWrite& arStream, T aValue)
{
    return arStream.DoWrite(aValue);
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown_DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown_DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown_DescriptionArray {
public:
    Unknown_DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown_DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown_DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown_DescriptionArray<8> Arbiters;
    Unknown_DescriptionArray<32> Agents;
};

class ActiveSetForStaticPathDescription;

extern ActiveSetForStaticPathDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForStaticPathDescription;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementAgentPathFollowerStandard {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentStairsHelper {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentStandard {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of an actor following a static path.  src: PC_PDB_2019 ActiveSetForStaticPathDescription
class ActiveSetForStaticPathDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForStaticPathDescription> {
public:
    ActiveSetForStaticPathDescription();

    char HandlerInitBuffer[256];
    char PathFollowerInitBuffer[8];
    char MovementHandlerStandardBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForStaticPathDescription>::BSTSingletonExplicit()
{
    BSTSingletonExplicit_pInstanceS_ActiveSetForStaticPathDescription = static_cast<ActiveSetForStaticPathDescription*>(this);
}

// src: PC_PDB_2019 0x140f358f0
ActiveSetForStaticPathDescription::ActiveSetForStaticPathDescription()
{
    Unknown_StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementAgentPathFollowerStandard::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentStairsHelper::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentStandard::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PathFollowerInitBuffer, sizeof(PathFollowerInitBuffer));
        WriteValue(stream, 0u);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(MovementHandlerStandardBuffer, sizeof(MovementHandlerStandardBuffer));
        WriteValue(stream, true);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementAgentPathFollowerStandard::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, PathFollowerInitBuffer);
    AddAgent(MovementHandlerAgentStairsHelper::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentStandard::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, MovementHandlerStandardBuffer);
}
}   // namespace ns_ActiveSetForStaticPathDescription_ctor

// @f4 0x140f35dd0  bspathfinding/movementcontrollerdescription.h:123
namespace ns_MovementControllerActiveSetDescription_AddAgent_4 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// One movement controller entry.  src: PC_PDB_2019 MovementControllerActiveSetDescription::Description
struct Unknown_Description {
    Unknown_Description(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer, uint32_t auiInitBufferSize)
        : Identifier(arIdentifier), MovementState(arMovementState), pInitBuffer(apInitBuffer), uiInitBufferSize(auiInitBufferSize)
    {
    }

    BSFixedString Identifier;
    BSFixedString MovementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// The raw storage of one Description inside the array's local buffer.
struct Unknown_DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<Description, N>.  src: PC_PDB_2019 MovementControllerActiveSetDescription (field type)
// Add uses the functor of the 32-entry (1024-byte) allocator, the only one added to here.
template <uint32_t N>
class Unknown_Array {
public:
    Unknown_Description* GetData()
    {
        Unknown_Description* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown_Description*>(local);
        } else {
            pData = static_cast<Unknown_Description*>(heap);
        }
        return pData;
    }

    void Add(const Unknown_Description& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(Unknown_Description));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (GetData() + index) Unknown_Description(item);
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        Unknown_DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    // Adds an agent with a 4-byte init buffer.  src: PC_PDB_2019 0x140f35dd0 (AddAgent<4>)
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer);

    Unknown_Array<8> Arbiters;
    Unknown_Array<32> Agents;
};

void MovementControllerActiveSetDescription::AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer)
{
    Agents.Add(Unknown_Description(arIdentifier, arMovementState, apInitBuffer, 4));
}
}   // namespace ns_MovementControllerActiveSetDescription_AddAgent_4

// @f4 0x140f35ec0  bspathfinding/movementcontrollerdescription.h:123
namespace ns_MovementControllerActiveSetDescription_AddAgent_8 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// One movement controller entry.  src: PC_PDB_2019 MovementControllerActiveSetDescription::Description
struct Unknown_Description {
    Unknown_Description(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer, uint32_t auiInitBufferSize)
        : Identifier(arIdentifier), MovementState(arMovementState), pInitBuffer(apInitBuffer), uiInitBufferSize(auiInitBufferSize)
    {
    }

    BSFixedString Identifier;
    BSFixedString MovementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// The raw storage of one Description inside the array's local buffer.
struct Unknown_DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<Description, N>.  src: PC_PDB_2019 MovementControllerActiveSetDescription (field type)
// Add uses the functor of the 32-entry (1024-byte) allocator, the only one added to here.
template <uint32_t N>
class Unknown_Array {
public:
    Unknown_Description* GetData()
    {
        Unknown_Description* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown_Description*>(local);
        } else {
            pData = static_cast<Unknown_Description*>(heap);
        }
        return pData;
    }

    void Add(const Unknown_Description& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(Unknown_Description));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (GetData() + index) Unknown_Description(item);
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        Unknown_DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    // Adds an agent with an 8-byte init buffer.  src: PC_PDB_2019 0x140f35ec0 (AddAgent<8>)
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer);

    Unknown_Array<8> Arbiters;
    Unknown_Array<32> Agents;
};

void MovementControllerActiveSetDescription::AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer)
{
    Agents.Add(Unknown_Description(arIdentifier, arMovementState, apInitBuffer, 8));
}
}   // namespace ns_MovementControllerActiveSetDescription_AddAgent_8

// @f4 0x140f35fb0  bspathfinding/movementcontrollerdescription.h:113
namespace ns_MovementControllerActiveSetDescription_AddArbiter_4 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// One movement controller entry.  src: PC_PDB_2019 MovementControllerActiveSetDescription::Description
struct Unknown_Description {
    Unknown_Description(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer, uint32_t auiInitBufferSize)
        : Identifier(arIdentifier), MovementState(arMovementState), pInitBuffer(apInitBuffer), uiInitBufferSize(auiInitBufferSize)
    {
    }

    BSFixedString Identifier;
    BSFixedString MovementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// The raw storage of one Description inside the array's local buffer.
struct Unknown_DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<Description, N>.  src: PC_PDB_2019 MovementControllerActiveSetDescription (field type)
// Add uses the functor of the 8-entry (256-byte) allocator, the only one added to here.
template <uint32_t N>
class Unknown_Array {
public:
    Unknown_Description* GetData()
    {
        Unknown_Description* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown_Description*>(local);
        } else {
            pData = static_cast<Unknown_Description*>(heap);
        }
        return pData;
    }

    void Add(const Unknown_Description& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(Unknown_Description));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (GetData() + index) Unknown_Description(item);
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        Unknown_DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    // Adds an arbiter with a 4-byte init buffer.  src: PC_PDB_2019 0x140f35fb0 (AddArbiter<4>)
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer);

    Unknown_Array<8> Arbiters;
    Unknown_Array<32> Agents;
};

void MovementControllerActiveSetDescription::AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer)
{
    Arbiters.Add(Unknown_Description(arIdentifier, arMovementState, apInitBuffer, 4));
}
}   // namespace ns_MovementControllerActiveSetDescription_AddArbiter_4

// @f4 0x140f36f80  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_MovementControllerActiveSetDescription_Description_256 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// One movement controller description: two names and two values.  src: PC_PDB_2019 0x140f36f80
struct Unknown_Description {
    Unknown_Description(Unknown_Description&& other)
        : first(other.first), second(other.second), value(other.value), extra(other.extra)
    {
    }

    BSFixedString first;
    BSFixedString second;
    uint64_t value;
    uint32_t extra;
};

// A BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256> >.
// src: PC_PDB_2019 0x140f36f80
class Unknown_Array {
public:
    Unknown_Description* GetData()
    {
        Unknown_Description* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown_Description*>(&local);
        } else {
            pData = static_cast<Unknown_Description*>(heap);
        }
        return pData;
    }

    // Adds amValue at the end; returns its index.  src: PC_PDB_2019 0x140f36f80
    uint32_t BSTArray_Add_MovementControllerActiveSetDescription_Description_256(Unknown_Description&& amValue);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[256];
    };
    BSTArrayBase base;
};

uint32_t Unknown_Array::BSTArray_Add_MovementControllerActiveSetDescription_Description_256(Unknown_Description&& amValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(Unknown_Description));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (GetData() + index) Unknown_Description(static_cast<Unknown_Description&&>(amValue));
    return index;
}
}   // namespace ns_BSTArray_Add_MovementControllerActiveSetDescription_Description_256

// @f4 0x140f37030  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_MovementControllerActiveSetDescription_Description_1024 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// One movement controller description: two names and two values.  src: PC_PDB_2019 0x140f37030
struct Unknown_Description {
    Unknown_Description(Unknown_Description&& other)
        : first(other.first), second(other.second), value(other.value), extra(other.extra)
    {
    }

    BSFixedString first;
    BSFixedString second;
    uint64_t value;
    uint32_t extra;
};

// A BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024> >.
// src: PC_PDB_2019 0x140f37030
class Unknown_Array {
public:
    Unknown_Description* GetData()
    {
        Unknown_Description* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown_Description*>(&local);
        } else {
            pData = static_cast<Unknown_Description*>(heap);
        }
        return pData;
    }

    // Adds amValue at the end; returns its index.  src: PC_PDB_2019 0x140f37030
    uint32_t BSTArray_Add_MovementControllerActiveSetDescription_Description_1024(Unknown_Description&& amValue);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[1024];
    };
    BSTArrayBase base;
};

uint32_t Unknown_Array::BSTArray_Add_MovementControllerActiveSetDescription_Description_1024(Unknown_Description&& amValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(Unknown_Description));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (GetData() + index) Unknown_Description(static_cast<Unknown_Description&&>(amValue));
    return index;
}
}   // namespace ns_BSTArray_Add_MovementControllerActiveSetDescription_Description_1024

// @f4 0x140f370e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_16_Add {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? localData : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16 >> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16 >>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocator<16 >* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019
    BSFixedString(const BSFixedString& other);

    uint64_t pData;
};

// src: PC_PDB_2019 0x140f370e0
template <>
uint32_t BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16 >>::Add(const BSFixedString& aValue)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSFixedString*>(GetData()) + index) BSFixedString(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_16_Add

// @f4 0x140f37320  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? localData : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64 >> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_64_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64 >>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocator<64 >* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019
    BSFixedString(const BSFixedString& other);

    uint64_t pData;
};

// src: PC_PDB_2019 0x140f37320
template <>
uint32_t BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64 >>::Add(const BSFixedString& aValue)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_64_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSFixedString*>(GetData()) + index) BSFixedString(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add
