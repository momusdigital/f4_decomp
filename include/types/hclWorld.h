// hclWorld: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkCriticalSection.h"

class hclClothInstance;
class hkJobQueue;

class hclAction;
class hclCollidable;
class hclWorldListener;
class hclWorld : public hkReferencedObject
{
public:
    virtual ~hclWorld();
    static void registerWithJobQueue(hkJobQueue *);
    void addClothInstance(hclClothInstance *);
    void removeClothInstance(hclClothInstance *);
    void stepSingleThreaded(float, void *);
    int calcStepBufferSize(int) const;
    void triggerPreStepNotifications() const;
    void triggerPostStepNotifications() const;
    void *_getNextAvailableBuffer();
    void _returnBuffer(void *);
    bool _reusingBuffers() const;
    void allocateBuffers(void *, int);
    void _operatorSequenceInitStep(hkJobQueue *, float, bool, void *);
    void _calcBufferStrategy(int, bool &, unsigned int &) const;

    __declspec(align(8)) uint8_t m_clothInstances[0x10];   // hkArray<hclClothInstance *,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_worldCollidables[0x10];   // hkArray<hclCollidable const *,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_actions[0x10];   // hkArray<hclAction const *,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_worldListeners[0x10];   // hkArray<hclWorldListener *,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_buffers[0x10];   // hkArray<void *,hkContainerHeapAllocator>, 0x50
    __declspec(align(8)) uint8_t m_bufferInUse[0x10];   // hkArray<bool,hkContainerHeapAllocator>, 0x60
    hkCriticalSection m_buffersCriticalSection;   // 0x70
    hkBool m_useLockedCache;   // 0x98
    hkBool m_onTheFlyNotifications;   // 0x99

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void registerWorldCollidable(const hclCollidable *);
    void unregisterWorldCollidable(const hclCollidable *);
    void addClothJobs(hkJobQueue *, int, float, void *, void *);
    void addValidClothJobs(hkJobQueue *, int, float, void *);
    void startStepMultiThreaded(hkJobQueue *, int, float, void *, void *);
    void finishStepMultiThreaded(float);
    void addWorldListener(hclWorldListener *);
    void addAction(const hclAction *);
    void firePostSimulateCallback(float);
    void _fullClothInitStep(hkJobQueue *, float, bool, void *, void *);
};   // 0xa0
