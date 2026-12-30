#include "f4_common.h"

// src: PC_PDB_2019 0x1400a63a0
class TESWorldSpace;

// Add the missing static templates at the public SourceFiles declaration.
#define FORM_RESOLVER_DECL template <class T> struct DefaultFormIDResolver
#define INIT_ITEM_T_DECL template <class T> static bool InitItemT(T*& apData, unsigned int& auiID, TESForm* apOwner)
#define INIT_ITEM_TT_DECL template <class T, class Resolver> static bool InitItemTT(T*& apData, unsigned int& auiID, TESForm* apOwner)
#define SourceFiles SourceFiles; FORM_RESOLVER_DECL; INIT_ITEM_T_DECL; INIT_ITEM_TT_DECL
#include "TESForm.h"
#undef SourceFiles
#undef INIT_ITEM_TT_DECL
#undef INIT_ITEM_T_DECL
#undef FORM_RESOLVER_DECL

// src: PC_PDB_2019 0x1400a63a0
template <>
bool TESForm::InitItemT<TESWorldSpace>(TESWorldSpace*& apData, unsigned int& auiID, TESForm* apOwner)
{
    return InitItemTT<TESWorldSpace, DefaultFormIDResolver<TESWorldSpace> >(apData, auiID, apOwner);
}
