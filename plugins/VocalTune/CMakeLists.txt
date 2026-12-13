INCLUDE(BuildPlugin)

BUILD_PLUGIN(vocaltune VocalTune.cpp VocalTuneControls.cpp VocalTuneControlDialog.cpp MOCFILES VocalTuneControls.h VocalTuneControlDialog.h EMBEDDED_RESOURCES artwork.svg)
