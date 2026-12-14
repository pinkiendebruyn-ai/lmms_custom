INCLUDE(BuildPlugin)

BUILD_PLUGIN(cosmichall CosmicHall.cpp CosmicHallControls.cpp CosmicHallControlDialog.cpp MOCFILES CosmicHallControls.h CosmicHallControlDialog.h EMBEDDED_RESOURCES artwork.svg)
