INCLUDE(BuildPlugin)

BUILD_PLUGIN(patcherrack PatcherRack.cpp PatcherRackControls.cpp PatcherRackControlDialog.cpp MOCFILES PatcherRackControls.h PatcherRackControlDialog.h EMBEDDED_RESOURCES artwork.svg)
