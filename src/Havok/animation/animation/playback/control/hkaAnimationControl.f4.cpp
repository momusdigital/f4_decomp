// Functions of Havok/animation/animation/playback/control/hkaAnimationControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419ab750  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:16
// Builds an animation control for a binding: empty weight arrays and listener list, full weight, then default track weights.




class hkaAnimationBinding : public hkReferencedObject
{
};

class hkaAnimationControlListener;

class hkaAnimationControl : public hkReferencedObject
{
public:
    hkaAnimationControl(const hkaAnimationBinding* binding);

protected:
    // src: PC_PDB_2019 0x1419abcd0
    void initWeights();

public:
    float localTime;
    float weight;
    hkArray<uint8_t> transformTrackWeights;
    hkArray<uint8_t> floatTrackWeights;
    hkRefPtr<const hkaAnimationBinding> binding;
    hkArray<hkaAnimationControlListener*> listeners;
    float motionTrackWeight;
};

// src: PC_PDB_2019 0x1419ab750
hkaAnimationControl::hkaAnimationControl(const hkaAnimationBinding* binding)
    : binding(binding)
{
    motionTrackWeight = 1.0f;
    weight = 1.0f;
    localTime = 0.0f;
    initWeights();
}

// @f4 0x1419ab800  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:25
namespace ns_hkaAnimationControl_dtor {
// src: PC_PDB_2019 0x1419ab800


extern "C" void* hkContainerHeapAllocator_s_alloc[];



template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

class hkaAnimationControl;

class hkaAnimationControlListener {
public:
    virtual void controlDeletedCallback(hkaAnimationControl* control) = 0;
};

class hkaAnimationBinding : public hkReferencedObject {};


class hkaAnimationControl : public hkBaseObject {
public:
    char f08[0x10];
    hkArray<unsigned char> m_transformTrackWeights; // 0x18
    hkArray<unsigned char> m_floatTrackWeights;     // 0x28
    hkRefPtr<hkaAnimationBinding> m_binding;        // 0x38
    hkArray<hkaAnimationControlListener*> m_listeners; // 0x40

    virtual ~hkaAnimationControl();
};

hkaAnimationControl::~hkaAnimationControl() {
    for (int i = 0; i < m_listeners.m_size; ++i) {
        m_listeners.m_data[i]->controlDeletedCallback(this);
    }
}
}   // namespace ns_hkaAnimationControl_dtor
