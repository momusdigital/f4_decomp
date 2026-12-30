// DebugText: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "shared/IDebugText.h"

struct DebugTextData;
class NiAVObject;
class NiColorA;
class NiNode;

class DebugTextExtraData;
class DebugText : public IDebugText
{
public:
    virtual ~DebugText();
    static DebugText *Instance(bool);
    static void ResetDebugMenu();
    static float GetDebugTextFontHeight();
    virtual void Reset();
    virtual int VAPrintX(int, int, int, const char *, char *, const NiColorA *);
    virtual const char *GetText(int, int, int);
    virtual bool ClearText(int, int, int);
    int Print(const char *, float, float, int, int, float, int, const NiColorA *);
    int Print(const char *, int);
    void DeleteAllDebugText();
    const char *GetDebugText(float, float, int);
    bool GetDebugText(char *, float, float, int);
    static void ScaleformDisplayDebugText();
    static void SetColor(DebugTextData &, const NiColorA *);
    static void ClearFloatingText(NiNode *, int);
    static void ClearFloatingText(NiAVObject *, int);

    __declspec(align(8)) uint8_t xFloatingTextList[0x18];   // NiTList<DebugTextData *>, 0x8
    __declspec(align(8)) uint8_t xPrintData[0x18];   // BSTArray<DebugText::sPrintData *,BSTArrayHeapAllocator>, 0x20
    BSSpinLock PrintLock;   // 0x38
    int iFontHeight;   // 0x40
    int iHeight[3];   // 0x44
    int iXLocation[3];   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void Free();
    static bool AddFloatingText(NiNode *, const char *, int, float);
    static bool AddFloatingText(NiAVObject *, const char *, int, float);
    static DebugTextExtraData *GetFloatingText(NiNode *, const char *, int, int &);
};   // 0x60
