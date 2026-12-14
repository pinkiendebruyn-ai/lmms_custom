INCLUDE(BuildPlugin)

BUILD_PLUGIN(automaster AutoMaster.cpp AutoMasterControls.cpp AutoMasterControlDialog.cpp MOCFILES AutoMasterControls.h AutoMasterControlDialog.h EMBEDDED_RESOURCES artwork.svg)
