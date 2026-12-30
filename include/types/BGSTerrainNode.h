// BGSTerrainNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSDistantTreeBlock;
class BGSTerrainChunk;
class BGSTerrainManager;
class NiNode;
class NiPoint2;
class NiPoint3;
class TESObjectCELL;

class BGSTerrainNode
{
public:
    // src: PC_PDB_2019
    enum CONTENT_TYPE
    {
        NONE,
        LAND,
        OBJECTS,
        TREES = 4,
        CLOUDS = 8,
        MAP = 0x10,
        OBJECT_VIS = 0x20,
        WATER_VIS = 0x40,
        OBJECT_TOGGLES = 0x80,
        ALL = 0x7f,
    };

    // src: PC_PDB_2019
    enum NodeState
    {
        DUMMY_NODE = 1,
        LAND_NOT_LOADED,
        LAND_LOADED = 4,
        LAND_SPLIT = 8,
        LAND_NO_FILE = 0x10,
        LAND_MASK = 0x1e,
        OBJECTS_NOT_LOADED = 0x20,
        OBJECTS_SPLIT = 0x40,
        OBJECTS_LOADED = 0x80,
        OBJECTS_NO_FILE = 0x100,
        OBJECTS_MASK = 0x1e0,
        TREES_NOT_LOADED = 0x200,
        TREES_LOADED = 0x400,
        TREES_NO_FILE = 0x800,
        TREES_MASK = 0xe00,
        CLOUDS_EXIST = 0x1000,
        NEEDS_UPDATE = 0x1000,
        NEEDS_TREE_VIS_UPDATE = 0x2000,
        INTERSECTS_LOADED_RANGE = 0x4000,
        FADE_IN = 0x8000,
        FADE_OUT_UNLOAD = 0x10000,
        FADE_OUT_SPLIT = 0x20000,
        FADE_MASK = 0x38000,
        LEVEL_4 = 0x800000,
        LEVEL_8 = 0x1000000,
        LEVEL_16 = 0x2000000,
        LEVEL_32 = 0x4000000,
        LEVEL_64 = 0x8000000,
        LEVEL_128 = 0x10000000,
        LEVEL_256 = 0x20000000,
        LEVEL_512 = 0x40000000,
        LEVEL_MASK = 0x7f800000,
        LEVEL_CALC_OFFSET = 0x15,
    };

    bool QState(const int) const;
    void Update(const NiPoint3 &, TESObjectCELL *, const unsigned int);
    bool UpdateTerrain(const NiPoint3 &, const bool, const bool);
    bool UpdateBlocks(const NiPoint3 &, const bool, const bool, const bool, const bool);
    bool UpdateTrees(const NiPoint3 &, const bool, const bool);
    void StartFade(const int);
    void StartFadeRecurse(const int);
    void UpdateFade();
    unsigned int GetLevel() const;
    void UnloadData(int);
    void UnloadDataRecurse(int);
    void CheckIntersectsLoadedRange();
    bool GetPointIsInNode(const NiPoint3 &);
    BGSTerrainChunk *GetChunkForPoint(const NiPoint3 &, const bool);
    BGSDistantTreeBlock *GetTreeBlockForPoint(const NiPoint3 &);
    void UpdateWaterVisibility(NiNode *);
    void UpdateBlockVisibility();
    BGSTerrainManager *QManager();
    void SetMapMode();
    void LeaveMapMode();
    void LoadMapData();
    void Show(bool);
    bool CheckNodeIntersectsViewFrustum2D();
    static void RefreshSettings();
    void CreateChildren(unsigned int);
    bool ShouldSplitTerrain(const NiPoint3 &);
    bool ShouldSplitObjects(const NiPoint3 &);
    float GetRangeSq(const NiPoint3 &);
    bool CheckNodeVisible(TESObjectCELL *, const bool);
    bool CheckBoxOnPositiveSideOfLine(const NiPoint2 &, const NiPoint2 &, const NiPoint2 *);

    BGSTerrainManager *pManager;   // 0x0
    __declspec(align(8)) uint8_t ChunkHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSB, 0x8
    __declspec(align(8)) uint8_t BlockHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTrait, 0x10
    __declspec(align(8)) uint8_t TreeHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<, 0x18
    __declspec(align(8)) uint8_t MapChunkHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSB, 0x20
    __declspec(align(8)) uint8_t MapBlockHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTrait, 0x28
    BGSTerrainNode *pChildren;   // 0x30
    BGSTerrainNode *pParent;   // 0x38
    unsigned int uiNodeState;   // 0x40
    unsigned int uiNodeNumber;   // 0x44
    short sBaseCellX;   // 0x48
    short sBaseCellY;   // 0x4a
    float fFade;   // 0x4c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    short GetX() const;
    short GetY() const;
    BGSTerrainNode *GetNodeForPoint(const NiPoint3 &, const unsigned int);
    static float DistToSquareSq(const NiPoint2 &, const float, const NiPoint2 &);
    bool ShouldLoadBlock(const NiPoint3 &);
    bool ShouldLoadTrees(const NiPoint3 &);
    bool GetInRangeSq(const NiPoint3 &, float);
};   // 0x50
