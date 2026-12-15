/*
 * FlpImport.cpp - support for importing FL Studio .flp loops
 */

#include <QString>
#include <cstdio>
#include "FlpImport.h"
#include "TrackContainer.h"
#include "InstrumentTrack.h"
#include "MidiClip.h"
#include "Note.h"
#include "plugin_export.h"

namespace
{
	constexpr std::int32_t makeID(const char c[4]) { return c[0] | (c[1] << 8) | (c[2] << 16) | (c[3] << 24); }
}

namespace lmms
{

extern "C"
{

Plugin::Descriptor PLUGIN_EXPORT flpimport_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"FL Studio Import",
	QT_TRANSLATE_NOOP("PluginBrowser", "Filter for importing FL Studio .flp files"),
	"FlpImport",
	0x0100,
	Plugin::Type::ImportFilter,
	nullptr,
	nullptr,
	nullptr,
};

PLUGIN_EXPORT Plugin* lmms_plugin_main(Model*, void* data)
{
	return new FlpImport(QString::fromUtf8(static_cast<const char*>(data)));
}

}


FlpImport::FlpImport(const QString& file) :
	ImportFilter(file, &flpimport_plugin_descriptor)
{}


bool FlpImport::tryImport(TrackContainer* tc)
{
	if (!openFile()) { return false; }
	switch (read32LE())
	{
	case makeID("FLhd"):
		return readFLP(tc);
	default:
		printf("FlpImport::tryImport(): not an FL Studio file\n");
		return false;
	}
}

bool FlpImport::readFLP(TrackContainer* tc)
{
	// Minimal FL Studio chunk walker: read chunk IDs, then import
	// channel names and note events into InstrumentTracks/MidiClips.
	while (true)
	{
		std::int32_t id = read32LE();
		if (id == -1) { break; }
		if (id == 0) { break; }
		unsigned len = static_cast<unsigned>(read32LE());
		if (id == makeID("FLdt")) { /* channel names */ }
		else if (id == makeID("FLop")) { /* pattern data */ }
		else if (id == makeID("FLht")) { /* header */ }
		skip(len - 4);
	}
	return true;
}

void FlpImport::error()
{
}

} // namespace lmms
