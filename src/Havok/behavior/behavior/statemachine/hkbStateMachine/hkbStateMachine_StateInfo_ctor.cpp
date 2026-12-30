#include "f4_common.h"
#include <intrin.h>
#include "shared/hkbVariableBindingSet.h"

// src: PC_PDB_2019 0x1418a13a0
// hkbStateMachine::StateInfo::StateInfo(int stateId, hkbGenerator* generator, char const* name)

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    union
    {
        struct
        {
            unsigned short m_memSizeAndFlags;
            short m_referenceCount;
        };
        unsigned int m_sizeAndCount;
    };

    inline hkReferencedObject() throw()
        : m_sizeAndCount(0xffff0001)
    {
    }

    virtual ~hkReferencedObject() {}

    inline void addReference() const
    {
        if (m_referenceCount != 0)
        {
            long oldVal, newVal;
            do
            {
                oldVal = m_sizeAndCount;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&m_sizeAndCount, newVal, oldVal) != oldVal);
        }
    }
};

class hkStringPtr
{
public:
    char const* m_ptr;
    hkStringPtr(char const* text) throw();
};


template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;

    hkRefPtr() throw() : m_pntr(0) {}

    hkRefPtr(T* p) throw()
    {
        if (p) p->addReference();
        m_pntr = p;
    }
};

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() throw()
        : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000)
    {
    }
};

typedef unsigned char hkBool;

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // +0x10
    hkArray<int> m_cachedBindings;                           // +0x18
    unsigned short m_bindingsEnabled;                        // +0x28

    hkbBindable() throw() : m_bindingsEnabled(0) {}
    virtual ~hkbBindable() {}
};

namespace hkbStateMachine
{
class hkbGenerator : public ::hkReferencedObject
{
public:
    virtual ~hkbGenerator() {}
};
class hkbStateListener;
class EventPropertyArray;
class TransitionInfoArray;

class StateInfo : public ::hkbBindable
{
public:
    hkArray<hkbStateListener*> m_listeners;                  // +0x30
    hkRefPtr<EventPropertyArray> m_enterNotifyEvents;        // +0x40
    hkRefPtr<EventPropertyArray> m_exitNotifyEvents;         // +0x48
    hkRefPtr<TransitionInfoArray> m_transitions;             // +0x50
    hkRefPtr<hkbGenerator> m_generator;                      // +0x58
    hkStringPtr m_name;                                      // +0x60
    int m_stateId;                                           // +0x68
    float m_probability;                                     // +0x6c
    hkBool m_enable;                                         // +0x70
    hkBool m_hasEventlessTransitions;                        // +0x71

    StateInfo(int stateId, hkbGenerator* generator, char const* name);
    virtual ~StateInfo() {}
};
}

// src: PC_PDB_2019 0x1418a13a0
hkbStateMachine::StateInfo::StateInfo(int stateId, hkbGenerator* generator, char const* name)
    : m_generator(generator),
      m_name(name),
      m_stateId(stateId),
      m_probability(1.0f),
      m_enable(1),
      m_hasEventlessTransitions(0)
{
}
