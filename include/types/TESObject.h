// TESObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "TESForm.h"

class NiAVObject;
class TESObjectREFR;
class TESWaterForm;

class TESObject : public TESForm
{
public:
    virtual ~TESObject();
    virtual bool IsBoundAnimObject();
    virtual TESWaterForm *GetWaterType() const;
    virtual bool IsAutoCalc() const;
    virtual void SetAutoCalc(bool);
    virtual void Clone3D(TESObjectREFR *, NiPointer<NiAVObject> &, bool);
    virtual void UnClone3D(TESObjectREFR *);
    virtual bool IsMarker();
    virtual bool IsOcclusionMarker();
    virtual bool ReplaceModel();
    virtual unsigned int IncRef();
    virtual unsigned int DecRef();
    virtual NiAVObject *LoadGraphics(TESObjectREFR *);
    virtual unsigned int GetRefCount() const;
    virtual bool IsObject() const;
    const char *GetModelFileName(TESObjectREFR *);
    void GetLODFlatFileName(TESObjectREFR *, char *);
    void GetDirectionalMaterialFilename(TESObjectREFR *, char *, bool);
    void GetScaledDirectionalMaterialFilename(TESObjectREFR *, char *, bool);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetModelCount();
    void ClearRequesterHandle(TESObjectREFR *);
    static NiAVObject *FindGeometryByName(NiAVObject *, const char *);
    void GetScaledModelFileName(TESObjectREFR *, char *);
};   // 0x20
