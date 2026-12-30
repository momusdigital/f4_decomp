// hknpMaterialLibrary: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpMaterial;
struct hknpMaterialDescriptor;
struct hknpMaterialId;

class hknpMaterialLibrary : public hkReferencedObject
{
public:
    virtual ~hknpMaterialLibrary();
    hknpMaterialId addEntry(const hknpMaterialDescriptor &);
    hknpMaterialId addEntry(const hknpMaterial &);
    const hknpMaterial &getEntry(hknpMaterialId) const;
    void updateEntry(hknpMaterialId, const hknpMaterial &);
    void removeEntry(hknpMaterialId);
    hknpMaterialId findEntryByName(const char *) const;

    __declspec(align(8)) uint8_t m_materialAddedSignal[0x8];   // hknpMaterialLibrary::MaterialAddedSignal, 0x10
    __declspec(align(8)) uint8_t m_materialModifiedSignal[0x8];   // hknpMaterialLibrary::MaterialModifiedSignal, 0x18
    __declspec(align(8)) uint8_t m_materialRemovedSignal[0x8];   // hknpMaterialLibrary::MaterialRemovedSignal, 0x20
    __declspec(align(8)) uint8_t m_entries[0x18];   // hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>, 0x28
};   // 0x40
