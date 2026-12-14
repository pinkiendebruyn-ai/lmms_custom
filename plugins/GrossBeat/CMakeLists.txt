INCLUDE(BuildPlugin)

BUILD_PLUGIN(grossbeat GrossBeat.cpp GrossBeatControls.cpp GrossBeatControlDialog.cpp MOCFILES GrossBeatControls.h GrossBeatControlDialog.h EMBEDDED_RESOURCES artwork.svg)
