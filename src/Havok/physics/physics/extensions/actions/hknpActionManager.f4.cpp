// Functions of Havok/physics/physics/extensions/actions/hknpActionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1414d4f30  Havok/physics/physics/extensions/actions/hknpActionManager.cpp:52
// src: PC_PDB_2019 0x1414d4f30

class hknpActionManager;
class hknpWorld;

// anonymous namespace'::hknpActionManagerEx::unsubscribeFromWorld
extern "C" void hknpActionManagerEx_unsubscribeFromWorld(hknpActionManager* manager);

class hkSignal
{
public:
    ~hkSignal() { destroy(); }

    void destroy();

private:
    void* m_slots;
};

template <typename T>
class hkSignal1 : public hkSignal
{
public:
    void fire(T value);
};

class hknpAction : public hkReferencedObject
{
public:
    virtual void getWorld();
    virtual void getBody();
    virtual void apply();
    virtual void step();
    virtual void detachFromManager(hknpActionManager* manager);
};

// The bitset of body ids the manager keeps: an array of 32-bit words.
class hkBitField
{
private:
    hkArray<unsigned int, hkContainerHeapAllocator> m_words;   // 0x28
    int m_numBits;                                             // 0x38
};

class hknpActionManager : public hkReferencedObject
{
public:
    struct Signals
    {
        hkSignal1<hknpAction*> m_actionAdded;      // 0x40
        hkSignal1<hknpAction*> m_actionRemoved;    // 0x48
    };

    virtual ~hknpActionManager();

private:
    hknpWorld* m_world;                                                     // 0x10
    hkArray<hkRefPtr<hknpAction>, hkContainerHeapAllocator> m_actions;      // 0x18
    hkBitField m_bodies;                                                    // 0x28
    Signals m_signals;                                                      // 0x40
};

hknpActionManager::~hknpActionManager()
{
    hknpActionManagerEx_unsubscribeFromWorld(this);

    for (int i = 0; i < m_actions.getSize(); ++i)
    {
        m_signals.m_actionRemoved.fire(m_actions[i].val());
        m_actions[i]->detachFromManager(this);
    }
}
