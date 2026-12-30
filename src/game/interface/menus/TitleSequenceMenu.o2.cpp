// Functions of game/interface/menus/TitleSequenceMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142acf290  Scaleform/src/kernel/sf_array.h:61
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142acf2e0  game/interface/menus/TitleSequenceMenu.cpp:16
// dynamic initializer for 'g_TitleSequenceMenuFactory'  // src: PDB 1.10.155

extern const char g_pTitleSequenceMenuNameA[];     // g_pTitleSequenceMenuNameA  // src: STRING "TitleSequenceMenu"
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;            // the shared UI instance (pinstanceS)
extern unsigned char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];  // static buffer backing the UI instance

// TMenuFactory<TitleSequenceMenu>::CreateMenu  // src: PDB 1.10.155
void* TMenuFactory_TitleSequenceMenu_g_pTitleSequenceMenuNameA_CreateMenu(const void* message);

// UI::UI, constructed in place in its static buffer  // src: PDB 1.10.155
void* UI_ctor(void* instanceBuffer);

// UI::RegisterMenu  // src: PDB 1.10.155
typedef void* (*CreateMenuFn)(const void*);
void UI_RegisterMenu(void* ui, const char* menuName, CreateMenuFn factory, void* reserved);

void init_g_TitleSequenceMenuFactory()
{
    void* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (ui == NULL) {
        ui = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = ui;
    }
    UI_RegisterMenu(ui, g_pTitleSequenceMenuNameA, TMenuFactory_TitleSequenceMenu_g_pTitleSequenceMenuNameA_CreateMenu, NULL);
}
