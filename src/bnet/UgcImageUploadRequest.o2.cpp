// Functions of bnet/UgcImageUploadRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x142628de0
struct Object;

struct Object
{
	void** pVtable;
};

extern char str_ugc_content_upload_image[];
extern void* bnet_UgcImageUploadRequest_vftable[];
void bnet_UgcUploadRequest_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* bnet_UgcImageUploadRequest_ctor_2(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	bnet_UgcUploadRequest_ctor(apThis, auiArg1, auiArg2, auiArg3, auiArg4, auiArg5, auiArg6, str_ugc_content_upload_image, auiArg7);
	apThis->pVtable = bnet_UgcImageUploadRequest_vftable;
	return apThis;
}
