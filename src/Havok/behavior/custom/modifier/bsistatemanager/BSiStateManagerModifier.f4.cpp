// Functions of Havok/behavior/custom/modifier/bsistatemanager/BSiStateManagerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbNodeInfo.h"
#include "types/hkbStateListener.h"

// @f4 0x141f67dc0  Havok/behavior/custom/modifier/bsistatemanager/BSIStateManagerModifier.cpp:57
namespace ns_BSIStateManagerModifier_dtor {
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
static inline hkMemoryAllocator& ContainerHeap() throw() {
    return *(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc;
}



struct hkVector4 {
    float x;
    float y;
    float z;
    float w;
};

class hkbModifier_hkbNode_dtor {
public:
    virtual ~hkbModifier_hkbNode_dtor();
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
};

class BSIStateManagerModifier : public hkbModifier_hkbNode_dtor {
public:
    virtual ~BSIStateManagerModifier();
    hkArray<hkVector4> states;
    hkBaseObject tracker;
};

// src: RTTI (vtable name stored first)
BSIStateManagerModifier::~BSIStateManagerModifier()
{
}
}   // namespace ns_BSIStateManagerModifier_dtor

// @f4 0x141f67e80  Havok/behavior/custom/modifier/bsistatemanager/BSIStateManagerModifier.cpp:72
namespace ns_BSIStateManagerModifier_isValid {
// Havok behavior: a state manager modifier is valid when it lists at least two states, each naming a set state
// machine node and a state that machine has.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;






// src: PC_PDB_2019 (class name)
class hkbCharacter;

// src: PC_PDB_2019 (class name)
class hkbStateMachine {
public:
    // src: PC_PDB_2019 0x14189bb90
    int getStateIndex(int stateId) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint8_t unk40;
    uint8_t unk41;
    uint8_t m_cloneState_m_storage;
    uint8_t m_type;  // src: Havok (the node type; 8 is a state machine)
};

extern const char str_Not_enough_states_set_up_in_manager_shou[];
extern const char str_Generator_set_at_array_index_d_is_not_ac[];
extern const char str_The_State_machine_ID_inside_array_index[];

// src: PC_PDB_2019 (class name)
class BSIStateManagerModifier {
public:
    // One managed state.  src: reasoned name
    struct StateData {
        hkbStateMachine* pStateMachine;  // src: reasoned name
        int stateID;                     // src: reasoned name
        int unk0C;
    };

    // src: PC_PDB_2019 0x141f67e80
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    StateData* stateData;  // src: reasoned name
    int numStates;         // src: reasoned name
};

// src: PC_PDB_2019 0x141f67e80
bool BSIStateManagerModifier::isValid(const hkbCharacter* character, hkStringPtr& arErrorString) const
{
    if (numStates < 2) {
        arErrorString = str_Not_enough_states_set_up_in_manager_shou;
        return false;
    }

    bool valid = true;
    for (int i = 0; valid && i < numStates; i++) {
        valid = false;
        const hkbStateMachine* stateMachine = stateData[i].pStateMachine;
        if (!stateMachine) {
            hkStringBuf errorString;
            errorString.printf("State machine at array index %d is not set", i);
            arErrorString = errorString.cString();
        } else if (stateMachine->m_type != 8) {
            hkStringBuf errorString;
            errorString.printf(str_Generator_set_at_array_index_d_is_not_ac, i);
            arErrorString = errorString.cString();
        } else if (stateMachine->getStateIndex(stateData[i].stateID) == -1) {
            hkStringBuf errorString;
            errorString.printf(str_The_State_machine_ID_inside_array_index, i);
            arErrorString = errorString.cString();
        } else {
            valid = true;
        }
    }
    return valid;
}
}   // namespace ns_BSIStateManagerModifier_isValid

// @f4 0x141f68130  Havok/behavior/custom/modifier/bsistatemanager/BSIStateManagerModifier.cpp:50
namespace ns_BSIStateManagerModifier_ctor_2 {
class hkbNode {
public:
    virtual ~hkbNode();
    unsigned char bindableState[40];
    uint64_t m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    signed char m_cloneState;
    unsigned char m_type;
    hkbNodeInfo* m_nodeInfo;
protected: hkbNode(const hkbNode&);
};
class hkbModifier : public hkbNode {
public:
    hkbModifier(const hkbModifier& m):hkbNode(m),m_enable(m.m_enable){}
    virtual ~hkbModifier();
    hkBool m_enable;
};
class hkbGenerator;
class BSIStateManagerModifier : public hkbModifier {
public:
    struct BSiStateData { hkbGenerator* m_pStateMachine;int m_StateID,m_iStateToSetAs; };
    class BSIStateManagerStateListener : public hkbStateListener {
    public:
        BSIStateManagerStateListener():m_pStateManager(0){}
        virtual ~BSIStateManagerStateListener();
        BSIStateManagerModifier* m_pStateManager;
    };
    virtual ~BSIStateManagerModifier();
    int m_iStateVar;
    hkArray<BSiStateData,hkContainerHeapAllocator> m_stateData;
    BSIStateManagerStateListener m_myStateListener;
protected:
    BSIStateManagerModifier(const BSIStateManagerModifier& arToCopy);
};
// src: PC_PDB_2019 0x141f68130
BSIStateManagerModifier::BSIStateManagerModifier(const BSIStateManagerModifier& arToCopy):hkbModifier(arToCopy),m_iStateVar(arToCopy.m_iStateVar),m_stateData() {
    m_myStateListener.m_pStateManager=this;
    m_stateData=arToCopy.m_stateData;
    m_userData|=3;
}

}   // namespace ns_BSIStateManagerModifier_ctor_2
