// Functions of Umbra/ImpTile in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1428e3f90
namespace Umbra
{
struct RelativeOffset
{
    uint32_t m_offset;

    bool isNull() const { return m_offset == 0; }
};

struct DataRange
{
    uint32_t offset;
    uint32_t count;
};

struct PortalData
{
    DataRange range;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;

    DataRange getRange() const { return range; }
};

class ImpTile
{
public:
    // src: reasoned name (sibling of Umbra::ImpTile::getViewTreeDataSize at 0x1428e4530, called alongside it in Umbra_Tome_getStatistic)
    static uint32_t getPortalDataSize(const ImpTile* tile);

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint16_t portalCount;
    uint16_t unk36;
    RelativeOffset portalDataOffset;
};

uint32_t ImpTile::getPortalDataSize(const ImpTile* tile)
{
    RelativeOffset offset = tile->portalDataOffset;
    if (offset.isNull())
        return 0;

    int portalCount = tile->portalCount;
    const PortalData* portals = reinterpret_cast<const PortalData*>(reinterpret_cast<const uint8_t*>(tile) + offset.m_offset);
    PortalData last = portals[portalCount - 1];
    // Q14: taking the address of the local PortalData copy preserves the /GS security cookie frame.
    const PortalData* lastPortal = &last;
    DataRange range = lastPortal->getRange();
    return static_cast<uint32_t>(static_cast<size_t>(range.count + range.offset) * 16 + portalCount * sizeof(PortalData));
}
}
