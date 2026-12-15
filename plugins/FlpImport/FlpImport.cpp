/*
 * FlpImport.cpp - support for importing FL Studio .flp loops
 */

#include <QString>
#include <map>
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
	// Validate the FLhd header chunk.
	std::int32_t id = read32LE();
	if (id != makeID("FLhd"))
	{
		qWarning("FlpImport::tryImport(): not a valid FL project");
		return false;
	}
	std::int32_t header_len = read32LE();
	if (header_len != 6)
	{
		qWarning("FlpImport::tryImport(): invalid file format");
		return false;
	}
	int type = read16LE();
	if (type != 0)
	{
		qWarning("FlpImport::tryImport(): unsupported file format type");
		return false;
	}
	int num_channels = read16LE();
	if (num_channels < 1 || num_channels > 1000)
	{
		qWarning("FlpImport::tryImport(): invalid number of channels");
		return false;
	}
	int ppq = read16LE();
	(void)ppq;

	// Locate the FLdt data chunk.
	std::int32_t dt_id = read32LE();
	if (dt_id != makeID("FLdt"))
	{
		qWarning("FlpImport::tryImport(): missing FLdt chunk");
		return false;
	}
	std::int32_t dt_len = read32LE();
	(void)dt_len;
	skip(dt_len);

	// Parse the event stream.
	return readEvents(tc);
}

bool FlpImport::readEvents(TrackContainer* tc)
{
	int cur_channel = -1;
	std::map<int, InstrumentTrack*> channelTracks;

	while (true)
	{
		int ev = readByte();
		if (ev < 0) { break; }

		unsigned int data = 0;
		if (ev < 64)
		{
			int b = readByte();
			if (b < 0) { break; }
			data = static_cast<unsigned int>(b);
		}
		else if (ev < 128)
		{
			int b0 = readByte();
			int b1 = readByte();
			if (b0 < 0 || b1 < 0) { break; }
			data = static_cast<unsigned int>(b0) | (static_cast<unsigned int>(b1) << 8);
		}
		else if (ev < 192)
		{
			int b0 = readByte();
			int b1 = readByte();
			int b2 = readByte();
			int b3 = readByte();
			if (b0 < 0 || b1 < 0 || b2 < 0 || b3 < 0) { break; }
			data = static_cast<unsigned int>(b0) | (static_cast<unsigned int>(b1) << 8)
				| (static_cast<unsigned int>(b2) << 16) | (static_cast<unsigned int>(b3) << 24);
		}
		else
		{
			// length prefixed text event
			int b = readByte();
			if (b < 0) { break; }
			unsigned int text_len = static_cast<unsigned int>(b) & 0x7F;
			int shift = 0;
			while (b & 0x80)
			{
				b = readByte();
				if (b < 0) { break; }
				text_len |= static_cast<unsigned int>(b & 0x7F) << (shift += 7);
			}
			if (b < 0) { break; }
			QByteArray raw;
			raw.resize(text_len);
			for (unsigned int i = 0; i < text_len; ++i)
			{
				int c = readByte();
				if (c < 0) { break; }
				raw[i] = static_cast<char>(c);
			}
			QString text = QString::fromLatin1(raw);

			switch (ev)
			{
			case 192: // FLP_Text_ChanName
				if (cur_channel >= 0 && channelTracks.count(cur_channel))
				{
					channelTracks[cur_channel]->setName(text);
				}
				break;
			case 193: // FLP_Text_PatName
				// pattern name; stored implicitly by pattern tracks
				break;
			case 224: // FLP_Text_PatternNotes
			{
				// 24-byte note records
				int count = static_cast<int>(text_len / 24);
				for (int i = 0; i < count; ++i)
				{
					const char* rec = raw.constData() + i * 24;
					if (!rec) { break; }
					int position = rec[0] | (rec[1] << 8) | (rec[2] << 16) | (rec[3] << 24);
					int channel = rec[6] | (rec[7] << 8);
					int length = rec[8] | (rec[9] << 8) | (rec[10] << 16) | (rec[11] << 24);
					int key = rec[12] | (rec[13] << 8);
					int velocity = rec[21];
					int pan = rec[20];
					auto it = channelTracks.find(channel);
					if (it == channelTracks.end()) { continue; }
					Note note(TimePos(length), TimePos(position), key,
						static_cast<volume_t>(velocity),
						static_cast<panning_t>(pan));
					MidiClip* clip = new MidiClip(it->second);
					it->second->addClip(clip);
					clip->addNote(note);
				}
				break;
			}
			default:
				break;
			}
			continue;
		}

		switch (ev)
		{
		case 64: // FLP_NewChan
		{
			cur_channel = static_cast<int>(data);
			InstrumentTrack* track = new InstrumentTrack(tc);
			tc->addTrack(track);
			channelTracks[cur_channel] = track;
			break;
		}
		case 65: // FLP_NewPat
			break;
		case 66: // FLP_Tempo
			// tempo (BPM) is stored in the project settings
			break;
		default:
			break;
		}
	}
	return true;
}

void FlpImport::error()
{
}

} // namespace lmms
