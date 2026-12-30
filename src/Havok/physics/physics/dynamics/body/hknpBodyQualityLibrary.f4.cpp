// Functions of Havok/physics/physics/dynamics/body/hknpBodyQualityLibrary in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14176f4c0  Havok/physics/physics/dynamics/body/hknpBodyQualityLibrary.cpp:27
namespace ns_hknpBodyQualityLibrary_ctor_hkFinishLoadedObjectFlag {

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned char m_padding08_10[0x08];
};

class hknpBodyQuality
{
public:
    hknpBodyQuality();

    unsigned char m_padding00_10[0x10];
};

class hknpBodyQualityLibrary : public hkReferencedObject
{
public:
    hknpBodyQualityLibrary(hkFinishLoadedObjectFlag flag);

    volatile unsigned __int64 m_qualityModifiedSignal;
    unsigned char m_padding18_20[0x08];
    hknpBodyQuality m_qualities[32];
};

// src: PC_PDB_2019 0x14176f4c0
hknpBodyQualityLibrary::hknpBodyQualityLibrary(hkFinishLoadedObjectFlag flag)
    : m_qualityModifiedSignal(0)
{
}
}   // namespace ns_hknpBodyQualityLibrary_ctor_hkFinishLoadedObjectFlag
