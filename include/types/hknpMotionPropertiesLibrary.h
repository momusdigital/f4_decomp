// hknpMotionPropertiesLibrary: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpMotionProperties;
struct hknpMotionPropertiesId;
class hknpWorld;

class hknpMotionPropertiesLibrary : public hkReferencedObject
{
public:
    virtual ~hknpMotionPropertiesLibrary();
    void initialize(const hknpWorld *);
    hknpMotionPropertiesId addEntry(const hknpMotionProperties &);
    const hknpMotionProperties &getEntry(hknpMotionPropertiesId) const;
    void updateEntry(hknpMotionPropertiesId, const hknpMotionProperties &);
    void removeEntry(hknpMotionPropertiesId);
    void removeUnusedEntries(const hknpWorld *, int);

    __declspec(align(8)) uint8_t m_entryAddedSignal[0x8];   // hknpMotionPropertiesLibrary::MotionPropertiesAddedSignal, 0x10
    __declspec(align(8)) uint8_t m_entryModifiedSignal[0x8];   // hknpMotionPropertiesLibrary::MotionPropertiesModifiedSignal, 0x18
    __declspec(align(8)) uint8_t m_entryRemovedSignal[0x8];   // hknpMotionPropertiesLibrary::MotionPropertiesRemovedSignal, 0x20
    __declspec(align(8)) uint8_t m_entries[0x18];   // hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeLi, 0x28
};   // 0x40
