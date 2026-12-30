// BSFaceGenModel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "types/BSTriShape.h"
#include "f4_common.h"
#include "BSNonReentrantSpinLock.h"
#include "NiPointer.h"
#include "NiRefObject.h"

class BSFaceGenMorphData;
class BSFixedString;
class BSTriShape;
class TESModelTri;

class BSFaceGenModel : public NiRefObject
{
public:
    virtual ~BSFaceGenModel();
    bool GetMorph(NiPointer<BSFaceGenMorphData> &) const;
    bool LoadModel(const char *, const char *, bool, bool, const char *);
    bool ApplyMorphToNewMesh(const BSFixedString &, TESModelTri *, NiPointer<BSTriShape> &, float);
    bool ApplyMorphToExistingMesh(const BSFixedString &, TESModelTri *, NiPointer<BSTriShape> &, float, bool);
    void UnloadMeshData();
    bool LoadModelMesh(const char *, const char *, bool, bool, const char *);

    __declspec(align(8)) uint8_t spMeshData[0x8];   // BSTSmartPointer<BSFaceGenModelMeshData,BSTSmartPointerIntrusiveRefCount>, 0x10
    BSNonReentrantSpinLock MeshProtect;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CreateNewMesh(NiPointer<BSTriShape> &);
};   // 0x20
