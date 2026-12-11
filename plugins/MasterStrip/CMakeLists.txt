INCLUDE(BuildPlugin)

BUILD_PLUGIN(masterstrip MasterStrip.cpp MasterStripControls.cpp MasterStripControlDialog.cpp MOCFILES MasterStripControls.h MasterStripControlDialog.h EMBEDDED_RESOURCES artwork.svg)
