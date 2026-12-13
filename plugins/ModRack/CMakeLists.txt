INCLUDE(BuildPlugin)

BUILD_PLUGIN(modrack ModRack.cpp ModRackControls.cpp ModRackControlDialog.cpp MOCFILES ModRackControls.h ModRackControlDialog.h EMBEDDED_RESOURCES artwork.svg)
