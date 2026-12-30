#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hclOperator.h"
#include "types/hclAction.h"

// src: reasoned from the bit field member layout and resize routine.
template <typename Words>
struct hkBitFieldStorage
{
    hkBitFieldStorage() : m_numBits(0) {}

    __forceinline void initializeEmpty()
    {
        m_words._setDataUnchecked(0, 0, Words::DONT_DEALLOCATE_FLAG);
        m_numBits = 0;
    }

    Words m_words;
    int m_numBits;
};

template <typename Storage>
class hkBitFieldBase
{
public:
    __forceinline void initializeEmpty() { m_storage.initializeEmpty(); }

    void setSizeAndFill(int startBit, int numBits, int fillValue) throw(); // Q14: The use here has no exception cleanup.

private:
    Storage m_storage;
};

typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > > hkBitField;

// src: PC_PDB_2019 0x141db2150
struct hclTransformSetUsage
{
    struct TransformTracker
    {
        __forceinline void initializeEmpty()
        {
            m_read.initializeEmpty();
            m_readBeforeWrite.initializeEmpty();
            m_written.initializeEmpty();
        }

        ~TransformTracker() throw(); // Q14: The use here has no exception cleanup.

        // src: reasoned from the transform usage queries.
        hkBitField m_read;
        hkBitField m_readBeforeWrite;
        hkBitField m_written;
    };
};

class hclSimClothData;
class hclBufferDefinition;
class hclClothState;

// src: RTTI. Members describe the transform set definition.
class hclTransformSetDefinition : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    int m_type;
    int m_numTransforms;
};

// src: PC_PDB_2019 0x141fb16d0
class hclClothData : public hkReferencedObject
{
public:
    enum Platform : unsigned int;

    hkStringPtr m_name;
    hkArray<const hclSimClothData*> m_simClothDatas;
    hkArray<const hclBufferDefinition*> m_bufferDefinitions;
    hkArray<const hclTransformSetDefinition*> m_transformSetDefinitions;
    hkArray<const hclOperator*> m_operators;
    hkArray<const hclClothState*> m_clothStateDatas;
    hkArray<const hclAction*> m_actions;
    hkEnum<Platform, unsigned int> m_targetPlatform;
};

// src: PC_PDB_2019 0x141fb16d0
class hclTransformSetUsageTracker
{
protected:
    hclTransformSetUsageTracker(const hclClothData* clothData) throw();

public:
    // src: PC_PDB_2019 0x141fb20d0
    struct ComponentTransformTrackers
    {
        enum { NUM_COMPONENTS = 2 };

        hclTransformSetUsage::TransformTracker m_componentTrackers[NUM_COMPONENTS];
    };

private:
    const hclClothData* m_clothData;
    hkArray<ComponentTransformTrackers> m_transformSetTransformUsage;
};

// Q14: Construct the component trackers in their array order.
template <>
__forceinline void hkArrayUtil::construct(
    hclTransformSetUsageTracker::ComponentTransformTrackers* entries,
    int count, hkTrait::TypeIsClass)
{
    typedef hclTransformSetUsageTracker::ComponentTransformTrackers Entry;
    typedef hclTransformSetUsage::TransformTracker Tracker;
    for (int entryIndex = 0; entryIndex < count; ++entryIndex)
    {
        Entry* entry = entries + entryIndex;
        if (entry)
        {
            Tracker* component = entry->m_componentTrackers;
            int remaining = Entry::NUM_COMPONENTS - 1;
            do
            {
                --remaining;
                component->initializeEmpty();
                ++component;
            } while (remaining >= 0);
        }
    }
}

// src: PC_PDB_2019 0x141fb16d0
hclTransformSetUsageTracker::hclTransformSetUsageTracker(const hclClothData* clothData) throw()
    : m_clothData(clothData)
{
    m_transformSetTransformUsage.setSize(clothData->m_transformSetDefinitions.getSize());

    for (int setIndex = 0; setIndex < clothData->m_transformSetDefinitions.getSize(); ++setIndex)
    {
        const hclTransformSetDefinition* const* definitions = clothData->m_transformSetDefinitions.begin();
        const int numTransforms = (*(setIndex + definitions))->m_numTransforms;
        for (int component = 0; component < ComponentTransformTrackers::NUM_COMPONENTS; ++component)
        {
            hclTransformSetUsage::TransformTracker& tracker =
                m_transformSetTransformUsage[setIndex].m_componentTrackers[component];
            tracker.m_read.setSizeAndFill(0, numTransforms, 0);
            tracker.m_readBeforeWrite.setSizeAndFill(0, numTransforms, 0);
            tracker.m_written.setSizeAndFill(0, numTransforms, 0);
        }
    }
}
