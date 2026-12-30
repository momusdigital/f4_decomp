// Functions of Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Manifold in the original source (src: PDB 1.10.155).
#include "f4_common.h"

class hknpCharacterProxyInternals;
// @f4 0x141a8b890  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Manifold.cpp:457
struct Contact {
    uint8_t unk00[0x40];
};

struct CandidateList {
    Contact* data;
    int32_t count;
};

struct Context {
    uint8_t unk00[0x28];
    int32_t limit;
};

float hknpCharacterProxyInternals_compareContacts(void* a, Context* context, Contact* candidate);

int32_t hknpCharacterProxyInternals_findContact(void* a, Context* referenceContact, CandidateList* contactList, float fitnessThreshold)
{
    int32_t best = -1;
    if (referenceContact->limit != 0x7fffffff)
    {
        float bestValue = fitnessThreshold;
        int32_t i = 0;
        while (i < contactList->count)
        {
            Contact* candidate = &contactList->data[i];
            float value = hknpCharacterProxyInternals_compareContacts(a, referenceContact, candidate);
            if (value < bestValue)
            {
                bestValue = value;
                best = i;
            }
            ++i;
        }
    }
    return best;
}
