INCLUDE(BuildPlugin)

BUILD_PLUGIN(ravepump RavePump.cpp RavePumpControls.cpp RavePumpControlDialog.cpp MOCFILES RavePumpControls.h RavePumpControlDialog.h EMBEDDED_RESOURCES artwork.svg)
