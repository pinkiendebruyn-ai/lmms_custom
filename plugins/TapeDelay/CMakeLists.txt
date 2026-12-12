INCLUDE(BuildPlugin)

BUILD_PLUGIN(tapedelay TapeDelay.cpp TapeDelayControls.cpp TapeDelayControlDialog.cpp MOCFILES TapeDelayControls.h TapeDelayControlDialog.h EMBEDDED_RESOURCES artwork.svg)
