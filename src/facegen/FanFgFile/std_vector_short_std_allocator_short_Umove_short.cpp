#include "f4_common.h"
#include <vector>
// std::vector<short>::_Umove<short*>  // src: modding community (Buffout 4 PDB)
template short* std::vector<short>::_Umove<short*>(short*, short*, short*);
