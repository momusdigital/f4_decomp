// BGSCameraPathManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiTPrimitiveArray.h"

class BGSCameraPath;
class NiFormArray;
class TESObjectREFR;

class BGSCameraPathManager
{
public:
    static BGSCameraPath *GetDefaultPath();
    void AddLoadedPath(BGSCameraPath *);
    void DestroyRootPathArrayForms();
    NiFormArray *GetRootPathArray();
    BGSCameraPath *GetCameraPathToPlay(TESObjectREFR *, TESObjectREFR *, float &);

    __declspec(align(8)) uint8_t PathArray[0x20];   // NiFormArray, 0x0
    NiTPrimitiveArray<BGSCameraPath *> LoadedPathArray;   // 0x20
    TESObjectREFR *pEvaluatingActionRef;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CreateDefaultPath();
    void InitLoadedPaths();
};   // 0x40
