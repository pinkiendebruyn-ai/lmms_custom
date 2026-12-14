INCLUDE(BuildPlugin)

BUILD_PLUGIN(wavecandy WaveCandy.cpp WaveCandyControls.cpp WaveCandyControlDialog.cpp MOCFILES WaveCandyControls.h WaveCandyControlDialog.h EMBEDDED_RESOURCES artwork.svg)
