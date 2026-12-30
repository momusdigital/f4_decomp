// Functions of bsanimation/BShkFloatController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x1416e6ee0  bsanimation/BShkFloatController.cpp:34
struct FloatValueTable {
    uint8_t pad00[0x62];
    int16_t count;
    int16_t valuesOffset;
};

struct FloatValueContext {
    const FloatValueTable* table;
};

struct BShkFloatController {
    uint8_t pad00[0x8];
    uint32_t uiSource;
    float GetRawValue(const FloatValueContext* context) const;
};

float BShkFloatController::GetRawValue(const FloatValueContext* arOutput) const {
    const FloatValueTable* table = arOutput->table;
    if (uiSource < static_cast<uint32_t>(table->count)) {
        const float* values = reinterpret_cast<const float*>(
            reinterpret_cast<const char*>(table) + table->valuesOffset);
        return values[uiSource];
    }
    return 0.0f;
}

// @f4 0x1416e6f10  Havok/behavior/behavior/generator/hkbGeneratorOutput.inl:226
// src: reasoned; a 16-byte element
struct TrackHeader {
    void* unk[2];
};

struct hkbGeneratorOutput {
    TrackHeader* m_tracks;  // 00
    TrackHeader* accessTrackHeader(int i) const;
};

// src: reasoned; address of element i + 1 (the first element is a header). Name unknown.
TrackHeader* hkbGeneratorOutput::accessTrackHeader(int trackId) const
{
    return m_tracks + trackId + 1;
}

// @f4 0x1416e6f20  Havok/behavior/behavior/generator/hkbGeneratorOutput.inl:241
// src: reasoned; a 16-byte directory entry whose +4 field is a byte offset from the block start
struct Entry {
    int unk00;       // 00
    short offset;    // 04
    short unk06;     // 06
    void* unk08;     // 08
};

// src: reasoned layout: a 16-byte header, then the entries
struct Tracks {
    void* unk00;                   // 00
    void* m_masterHeader_m_unused;                   // 08
    Entry entries[1];    // 10
};

struct Handle {
    Tracks* block;  // 00
};

// src: reasoned; the address entry i points at inside the block. Name unknown.
char* hkbGeneratorOutput_getTrackDataReal(const Handle* handle, int trackId)
{
    Tracks* block = handle->block;
    return (char*)block + block->entries[trackId].offset;
}
