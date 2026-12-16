#ifndef LMMS_UDP_MIDI_BRIDGE_H
#define LMMS_UDP_MIDI_BRIDGE_H

#include <QObject>
#include <QUdpSocket>

namespace lmms
{

class UdpMidiBridge : public QObject
{
	Q_OBJECT
public:
	static UdpMidiBridge* instance();

	explicit UdpMidiBridge(QObject* parent = nullptr);
	~UdpMidiBridge() override;

public slots:
	void readyRead();

private:
	QUdpSocket m_socket;
};

} // namespace lmms

#endif // LMMS_UDP_MIDI_BRIDGE_H
