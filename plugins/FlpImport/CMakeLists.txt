INCLUDE(BuildPlugin)

IF (NOT MSVC)
	ADD_COMPILE_OPTIONS(-Wno-error=unknown-pragmas -Wno-error=maybe-uninitialized)
ENDIF()

BUILD_PLUGIN(flpimport FlpImport.cpp FlpImport.h
	MOCFILES FlpImport.h)
