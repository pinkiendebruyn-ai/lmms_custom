#include "UdpMidiBridge.h"

#include <QHostAddress>
#include <QByteArray>
#include <cstdlib>

#include "Engine.h"
#include "Song.h"
#include "InstrumentTrack.h"
#include "MidiEvent.h"

namespace lmms
{

UdpMidiBridge* UdpMidiBridge::instance()
{
	static UdpMidiBridge bridge;
	return &bridge;
}

UdpMidiBridge::UdpMidiBridge(QObject* parent) : QObject(parent)
{
	int port = 9900;
	if (const char* env = std::getenv("LMMS_UDP_MIDI_PORT")) {
		port = std::atoi(env);
	}
	m_socket.bind(QHostAddress::LocalHost, port);
	connect(&m_socket, &QUdpSocket::readyRead, this, &UdpMidiBridge::readyRead);
}

UdpMidiBridge::~UdpMidiBridge() = default;

void UdpMidiBridge::readyRead()
{
	while (m_socket.hasPendingDatagrams()) {
		char buf[3];
		int size = m_socket.readDatagram(buf, 3, nullptr, nullptr);
		if (size <= 0) continue;
		QByteArray data(buf, size);
		if (data.size() < 1) continue;
		const uint8_t status = static_cast<uint8_t>(data[0]);
		const int type = status & 0xF0;
		const int channel = status & 0x0F;
		int16_t param1 = 0;
		int16_t param2 = 0;
		if (data.size() > 1) param1 = static_cast<int16_t>(data[1]);
		if (data.size() > 2) param2 = static_cast<int16_t>(data[2]);
		MidiEvent ev(static_cast<MidiEventTypes>(type), static_cast<int8_t>(channel), param1, param2);
		Song* song = Engine::getSong();
		if (!song) continue;
		for (auto t : song->tracks()) {
			InstrumentTrack* it = dynamic_cast<InstrumentTrack*>(t);
			if (!it) continue;
			if (!it->midiPort()->isInputEnabled()) continue;
			int ch = it->midiPort()->inputChannel();
			if ((ch == 0 || ch == channel + 1)) {
				it->processInEvent(ev);
			}
		}
	}
}

} // namespace lmms
