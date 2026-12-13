INCLUDE(BuildPlugin)

BUILD_PLUGIN(glitchtape GlitchTape.cpp GlitchTapeControls.cpp GlitchTapeControlDialog.cpp MOCFILES GlitchTapeControls.h GlitchTapeControlDialog.h EMBEDDED_RESOURCES artwork.svg)
