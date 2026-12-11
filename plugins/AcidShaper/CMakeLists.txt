INCLUDE(BuildPlugin)

BUILD_PLUGIN(acidshaper AcidShaper.cpp AcidShaperControls.cpp AcidShaperControlDialog.cpp MOCFILES AcidShaperControls.h AcidShaperControlDialog.h EMBEDDED_RESOURCES artwork.svg)
