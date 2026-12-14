INCLUDE(BuildPlugin)

BUILD_PLUGIN(scriptlab ScriptLab.cpp ScriptLabControls.cpp ScriptLabControlDialog.cpp MOCFILES ScriptLabControls.h ScriptLabControlDialog.h EMBEDDED_RESOURCES artwork.svg)
