#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class DetectionLevels {
    int16_t levels[2];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Clear();
    bool Merge(DetectionLevels);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int QVisualDetectionLevel() const;
    int QSoundDetectionLevel() const;
    void SetDetectionLevels(int, int);
};
