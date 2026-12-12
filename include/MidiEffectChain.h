#ifndef LMMS_MIDI_EFFECT_CHAIN_H
#define LMMS_MIDI_EFFECT_CHAIN_H

#include <QObject>

namespace lmms
{
class MidiEffectChain : public QObject
{
	Q_OBJECT
public:
	MidiEffectChain(QObject* parent = nullptr) : QObject(parent) {}
};
}
#endif
