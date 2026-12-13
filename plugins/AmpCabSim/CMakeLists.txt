INCLUDE(BuildPlugin)

BUILD_PLUGIN(ampcabsim AmpCabSim.cpp AmpCabSimControls.cpp AmpCabSimControlDialog.cpp MOCFILES AmpCabSimControls.h AmpCabSimControlDialog.h EMBEDDED_RESOURCES artwork.svg)
