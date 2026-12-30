#include "hkPlanarPrelude.h"
#include "BSFixedString.h"

// src: PC_PDB_2019 0x14172fd60 (`anonymous namespace'::ApplyIntervalSaveInformation, BSAnimation/BShkbSaveLoadUtils.cpp)

bool operator==(const BSFixedString& lhs, const char* rhs);   // 0x141b42020

// src: PC_PDB_2019 (hkbStateMachine::TransitionInfo, 0x48 bytes)
struct hkbTransitionInfo {
    char pad00[0x30];
    int m_eventId;          // 0x30
    int m_toStateId;        // 0x34
    char pad38[0x0a];
    short m_flags;          // 0x42
    char pad44[4];
};

// src: PC_PDB_2019 (hkbStateMachine::TransitionInfoArray: hkReferencedObject + m_transitions)
struct TransitionInfoArray : public hkReferencedObject {
    hkArray<hkbTransitionInfo> m_transitions;   // 0x10
};

// src: PC_PDB_2019 (hkbStateMachine::StateInfo)
struct hkbStateInfo {
    char pad00[0x50];
    TransitionInfoArray* m_transitions;      // 0x50
    char pad58[8];
    unsigned __int64 m_name;                    // 0x60 (hkStringPtr)
};

// src: PC_PDB_2019 (layout of the used fields)
class hkbStateMachine {
public:
    int getStateIndex(int stateId) const;       // 0x14189bb90
    char pad00[0xc0];
    int m_currentStateId;                       // 0xc0
    char padc4[0x0c];
    hkArray<hkbStateInfo*> m_states;            // 0xd0
    TransitionInfoArray* m_wildcardTransitions;   // 0xe0
    char pade8[0x18];
    hkArray<unsigned char> m_transitionFlags;   // 0x100
    hkArray<unsigned char> m_wildcardTransitionFlags;   // 0x110
};

// src: PC_PDB_2019 (hkbBehaviorGraphStringData)
struct hkbBehaviorGraphStringData {
    char pad00[0x10];
    hkArray<unsigned __int64> m_eventNames;     // 0x10 (hkStringPtr)
};

// src: PC_PDB_2019 (hkbBehaviorGraphData)
struct hkbBehaviorGraphData {
    char pad00[0x68];
    hkbBehaviorGraphStringData* m_stringData;   // 0x68
};

// src: PC_PDB_2019 (hkbBehaviorGraph)
class hkbBehaviorGraph {
public:
    char pad00[0xc8];
    hkbBehaviorGraphData* m_data;               // 0xc8
};

namespace BShkbUtils {
    // src: reasoned (24 bytes: two names and three flags)
    struct SavedIntervalTransitionInfo {
        BSFixedString kStateName;
        BSFixedString kEventName;
        bool bWildcard;
        bool bUseTriggerInterval;
        bool bUseInitiateInterval;
    };
}

// src: reasoned (BSScrapArray<BShkbUtils::SavedIntervalTransitionInfo>: scrap heap, buffer, capacity, size)
struct SavedIntervalArray {
    void* heap;
    BShkbUtils::SavedIntervalTransitionInfo* data;
    unsigned int capacity;
    unsigned int pad14;
    unsigned int size;      // 0x18 (BSTArrayBase after the 24-byte allocator)
};

void ApplyIntervalSaveInformation(const hkbBehaviorGraph& arLocalBehavior, hkbStateMachine& arStateMachine,
                   const SavedIntervalArray& arIntervalDataA, unsigned short usStartIndex, unsigned short usNumDataToUse)
{
    if (arLocalBehavior.m_data == 0)
        return;
    const hkbBehaviorGraphStringData* pStringData = arLocalBehavior.m_data->m_stringData;
    if (pStringData == 0)
        return;

    const hkbStateInfo* pState = arStateMachine.m_states[arStateMachine.getStateIndex(arStateMachine.m_currentStateId)];
    const hkArray<hkbTransitionInfo>* pStateTransitions = pState->m_transitions ? &pState->m_transitions->m_transitions : 0;
    hkArray<unsigned char>* pStateFlags = &arStateMachine.m_transitionFlags;
    const hkArray<hkbTransitionInfo>* pWildcardTransitions = !arStateMachine.m_wildcardTransitions ? 0 : &arStateMachine.m_wildcardTransitions->m_transitions;
    hkArray<unsigned char>* pWildcardFlags = &arStateMachine.m_wildcardTransitionFlags;

    unsigned int uiEnd = arIntervalDataA.size;
    if ((unsigned int)(usStartIndex + usNumDataToUse) < uiEnd)
        uiEnd = usStartIndex + usNumDataToUse;

    for (unsigned int i = usStartIndex; i < uiEnd; ++i) {
        const BShkbUtils::SavedIntervalTransitionInfo& rData = arIntervalDataA.data[i];
        const hkArray<hkbTransitionInfo>* pTransitions = rData.bWildcard ? pWildcardTransitions : pStateTransitions;
        hkArray<unsigned char>* pFlags = rData.bWildcard ? pWildcardFlags : pStateFlags;

        bool bFound = false;
        for (int j = 0; !bFound && pTransitions && j < pTransitions->getSize(); ++j) {
            const hkbTransitionInfo& rTransition = (*pTransitions)[j];
            if (!(rTransition.m_flags & 0x20) && ((rTransition.m_flags & 1) || (rTransition.m_flags & 2))) {
                int iToStateIndex = arStateMachine.getStateIndex(rTransition.m_toStateId);
                if (iToStateIndex >= 0 && iToStateIndex < arStateMachine.m_states.getSize() &&
                    rTransition.m_eventId >= 0 && rTransition.m_eventId <= pStringData->m_eventNames.getSize()) {
                    if (rData.kStateName == (const char*)(arStateMachine.m_states[iToStateIndex]->m_name & ~1ULL)) {
                        if (rData.kEventName == (const char*)(pStringData->m_eventNames[rTransition.m_eventId] & ~1ULL)) {
                            (*pFlags)[j] = rData.bUseTriggerInterval ? ((*pFlags)[j] | 2) : ((*pFlags)[j] & ~2);
                            (*pFlags)[j] = rData.bUseInitiateInterval ? ((*pFlags)[j] | 1) : ((*pFlags)[j] & ~1);
                            bFound = true;
                        }
                    }
                }
            }
        }
    }
}
