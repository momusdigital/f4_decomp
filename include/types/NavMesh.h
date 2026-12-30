// NavMesh: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "shared/TESChildCell.h"
#include "types/BSNavmesh.h"

struct FORM;
class NavMeshInfo;
struct NavMeshWarningData;
class NiPoint3;
class TESFile;
class TESForm;
class TESObjectCELL;

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    virtual ~NavMesh();
    virtual void Save();
    virtual bool SavesBefore(TESForm *);
    virtual bool SavesBefore(FORM *);
    virtual bool ProcessBeforeSave();
    TESObjectCELL *GetParentCell() const;
    virtual TESObjectCELL *GetSaveParentCell() const;
    virtual unsigned int QNavmeshID() const;
    void ClearNavMesh(bool, bool);
    void DeleteTriangle(unsigned short);
    void DeleteDoorPortalFromArray(unsigned int);
    void SetNavMeshInfo(NavMeshInfo *);
    bool UpdateNavMeshInfo();
    void LinkSingleTriangle(unsigned short);
    bool TryFixPortalEdgeIndices();
    static void FixPortalsFromNavMeshDeletion(NavMeshInfo *);
    void SetParentCell(TESObjectCELL *);
    virtual bool Load(TESFile *);
    virtual bool BelongsInGroup(FORM *, bool, bool);
    virtual void InitItemImpl();
    void ForceSetFormID(unsigned int);
    bool CheckNavMesh(bool, BSTArray<NavMeshWarningData,BSTArrayHeapAllocator> *);
    static bool IsValidVertexLocation(const NiPoint3 &);
    bool CheckNavMeshAgainstNeighbors();
    unsigned short AddNewTriangle(unsigned short, unsigned short, unsigned short);
    bool CheckCollinear(unsigned short, unsigned short, unsigned short);
    void ClearCoverData(bool);
};   // 0x230
