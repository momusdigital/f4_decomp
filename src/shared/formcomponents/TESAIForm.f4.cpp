// Functions of shared/formcomponents/TESAIForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ab820  shared/formcomponents/TESAIForm.cpp:34
namespace ns_init_fConfidenceAverage {
// src: PC_PDB_2019 0x1429ab820: fConfidenceAverage. One definition, two functions: its dynamic initializer 0x1429ab820 and its atexit
// destructor 0x142b578e0.
SettingT<GameSettingCollection> fConfidenceAverage("fConfidenceAverage", 1.0f);
}   // namespace ns_init_fConfidenceAverage

// @f4 0x1429ab890  shared/formcomponents/TESAIForm.cpp:33
namespace ns_init_fConfidenceBrave {
// src: PC_PDB_2019 0x1429ab890: fConfidenceBrave. One definition, two functions: its dynamic initializer 0x1429ab890 and its atexit
// destructor 0x142b57920.
SettingT<GameSettingCollection> fConfidenceBrave("fConfidenceBrave", 0.5f);
}   // namespace ns_init_fConfidenceBrave

// @f4 0x1429ab900  shared/formcomponents/TESAIForm.cpp:35
// src: PC_PDB_2019 0x1429ab900: fConfidenceCautious. One definition, two functions: its dynamic initializer 0x1429ab900 and its atexit
// destructor 0x142b57960.
SettingT<GameSettingCollection> fConfidenceCautious("fConfidenceCautious", 2.0f);

// @f4 0x1429ab970  shared/formcomponents/TESAIForm.cpp:36
namespace ns_init_fConfidenceCowardly {
// src: PC_PDB_2019 0x1429ab970: fConfidenceCowardly. One definition, two functions: its dynamic initializer 0x1429ab970 and its atexit
// destructor 0x142b579a0.
SettingT<GameSettingCollection> fConfidenceCowardly("fConfidenceCowardly", 1000.0f);
}   // namespace ns_init_fConfidenceCowardly

// @f4 0x1429ab9e0  shared/formcomponents/TESAIForm.cpp:32
// src: PC_PDB_2019 0x1429ab9e0: fConfidenceFoolhardy. One definition, two functions: its dynamic initializer 0x1429ab9e0 and its atexit
// destructor 0x142b579e0.
SettingT<GameSettingCollection> fConfidenceFoolhardy("fConfidenceFoolhardy", 0.0f);

// @f4 0x142b578e0
namespace ns_atexit_fConfidenceAverage {
// src: PC_PDB_2019 0x1429ab820: fConfidenceAverage. One definition, two functions: its dynamic initializer 0x1429ab820 and its atexit
// destructor 0x142b578e0.
SettingT<GameSettingCollection> fConfidenceAverage("fConfidenceAverage", 1.0f);
}   // namespace ns_atexit_fConfidenceAverage

// @f4 0x142b57920
// src: PC_PDB_2019 0x1429ab890: fConfidenceBrave. One definition, two functions: its dynamic initializer 0x1429ab890 and its atexit
// destructor 0x142b57920.
SettingT<GameSettingCollection> fConfidenceBrave("fConfidenceBrave", 0.5f);

// @f4 0x142b57960
namespace ns_atexit_fConfidenceCautious {
// src: PC_PDB_2019 0x1429ab900: fConfidenceCautious. One definition, two functions: its dynamic initializer 0x1429ab900 and its atexit
// destructor 0x142b57960.
SettingT<GameSettingCollection> fConfidenceCautious("fConfidenceCautious", 2.0f);
}   // namespace ns_atexit_fConfidenceCautious

// @f4 0x142b579a0
// src: PC_PDB_2019 0x1429ab970: fConfidenceCowardly. One definition, two functions: its dynamic initializer 0x1429ab970 and its atexit
// destructor 0x142b579a0.
SettingT<GameSettingCollection> fConfidenceCowardly("fConfidenceCowardly", 1000.0f);

// @f4 0x142b579e0
namespace ns_atexit_fConfidenceFoolhardy {
// src: PC_PDB_2019 0x1429ab9e0: fConfidenceFoolhardy. One definition, two functions: its dynamic initializer 0x1429ab9e0 and its atexit
// destructor 0x142b579e0.
SettingT<GameSettingCollection> fConfidenceFoolhardy("fConfidenceFoolhardy", 0.0f);
}   // namespace ns_atexit_fConfidenceFoolhardy
