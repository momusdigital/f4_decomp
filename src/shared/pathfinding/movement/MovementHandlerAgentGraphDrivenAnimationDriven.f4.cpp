// Functions of shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/MovementHandlerUpdateDataSmallDelta.h"
#include "types/MovementAgent.h"

// @f4 0x140282d90  shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven.cpp:118
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_UpdateSmallDelta {

class TESObjectREFRBase {
public:
	virtual void V0();
	unsigned char raw[0x18];
};


template <class T>
class NiPointer {
public:
	T* m_pObject;

	NiPointer() : m_pObject(0) {}
};

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
	unsigned int bits;
};



template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
	static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& arHandle, NiPointer<T>& arPointer);
};

namespace AnimationSystemUtils {
	bool IsActiveGraphInTransition(const TESObjectREFR& arRefr);
}

struct MovementInterfaceId;
extern MovementInterfaceId IMovementMotionDrivenControl_TypeString;

struct MovementHandlerOutputDataSmallDelta {
	float angles[4];
	float translation[4];
	float speed;
};

struct MovementHandlerAgentUpdateDataSmallDelta {
	MovementHandlerUpdateDataSmallDelta& rUpdateData;
	MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;
};

class IMovementMotionDrivenControl {
public:
	virtual void V0();
	virtual void SetAnimationDriven();
	virtual void SetMotionDriven();
	virtual void SetAnimationDrivenAllowRotation();
	virtual void GetMotionDriven();
	virtual void GetAnimationDriven();
	virtual bool IsControlled() const;
	virtual void GetGraphDriven();
	virtual void SetDriven(bool abDriven);
};

class IMovementControllerRegisterInterface {
public:
	virtual void V0();
	virtual void RegisterInterface();
	virtual void V2();
	virtual IMovementMotionDrivenControl* QueryInterface(MovementInterfaceId& arId);
};

class IMovementState {
public:
	virtual void V0();
	virtual void DoGetNumericID();
	virtual void DoGetPathingLocation();
	virtual void DoGetLocation();
	virtual void DoGetEulerAngles();
	virtual float GetCurrentSpeed();
	virtual void DoGetAnimationSpeed();
	virtual void DoGetCurrentSpeed();
	virtual void ApplyTranslation(float* apTranslation);
	virtual void WriteOutput(MovementHandlerOutputDataSmallDelta& arOutput);
};

class MovementAgent {
public:
	virtual void V0();
	unsigned int uiRefCount;
	IMovementState* driver;
};

class IMovementHandlerAgent {
public:
	virtual void V0();
	virtual void GetHandlerAgentType();
	virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);
};

class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {};

// src: PC_PDB_2019 0x140282d90
class MovementHandlerAgentGraphDrivenAnimationDriven : public MovementHandlerAgent {
public:
	struct StateData {
		int state;
	};

	virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);

	StateData State;
	IMovementControllerRegisterInterface* pRegisterInterface;
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hRefr;
};

void MovementHandlerAgentGraphDrivenAnimationDriven::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData) {
	IMovementMotionDrivenControl* control = pRegisterInterface ? pRegisterInterface->QueryInterface(IMovementMotionDrivenControl_TypeString) : 0;
	if (State.state == 1) {
		NiPointer<TESObjectREFR> sprefr;
		BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRefr, sprefr);
		TESObjectREFR* refr = sprefr.m_pObject;
		struct ReferenceGuard {
			TESObjectREFR& object;
			~ReferenceGuard() { object.DecRefCount(); }
		};
		if (refr) {
			ReferenceGuard reference = { *refr };
			if (!AnimationSystemUtils::IsActiveGraphInTransition(*refr)) {
				if (control) {
					control->SetDriven(true);
					State.state = 2;
				} else {
					State.state = 0;
				}
			}
		}
	}
	driver->WriteOutput(arUpdateData.rOutputDataSoFar);
	arUpdateData.rOutputDataSoFar.speed = driver->GetCurrentSpeed();
	if (!control || !control->IsControlled())
		driver->ApplyTranslation(arUpdateData.rOutputDataSoFar.translation);
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_UpdateSmallDelta

// @f4 0x1429bea20  shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven.cpp:26
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S2_MovementHandlerAgentGraphDrivenAnimation;
extern BSFixedString typeString_MovementHandlerAgentGraphDrivenAnimation;
extern void* autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven;
extern const void* AutoRegisterFactory_vftable_MovementHandlerAgentGraphDrivenAnimationDriven;
extern const void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentGraphDrivenAnimationDriven;
void atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString();
void atexit_autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance_MovementAgent();
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_MovementAgent(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_MovementAgent(table);
    }
}

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentGraphDrivenAnimationDriven>.
// src: PC_PDB_2019 0x1429bea20
int InitMovementHandlerAgentGraphDrivenAnimationDrivenCreator() {
    {
        if ((S2_MovementHandlerAgentGraphDrivenAnimation & 1) == 0) {
            S2_MovementHandlerAgentGraphDrivenAnimation |= 1;
            new (&typeString_MovementHandlerAgentGraphDrivenAnimation) BSFixedString("Graph Driven Animation Driven Handler Agent");
            atexit(atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString);
        }
        autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementHandlerAgentGraphDrivenAnimationDriven));
        void* creator = &autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementHandlerAgentGraphDrivenAnimation, creator);
        autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentGraphDrivenAnimationDriven));
        MovementAgent::RegisterSaveType(131, typeString_MovementHandlerAgentGraphDrivenAnimation);
    }
    return atexit(atexit_autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven);
}
