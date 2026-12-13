#include "AdditiveHarmonic.h"

#include "embed.h"
#include "plugin_export.h"
#include "NotePlayHandle.h"
#include "Engine.h"
#include "AudioEngine.h"

#include <cmath>

namespace lmms
{

extern "C"
{
Plugin::Descriptor PLUGIN_EXPORT additiveharmonic_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"AdditiveHarmonic",
	QT_TRANSLATE_NOOP("PluginBrowser", "4-operator polyphonic FM synthesizer."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Instrument,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};
}

AdditiveHarmonic::AdditiveHarmonic(InstrumentTrack* _instrument_track) :
	Instrument(_instrument_track, &additiveharmonic_plugin_descriptor),
	m_volumeModel(1.0f, 0.0f, 2.0f, 0.001f, this),
	m_attackModel(10.0f, 1.0f, 1000.0f, 1.0f, this),
	m_decayModel(100.0f, 1.0f, 2000.0f, 1.0f, this),
	m_sustainModel(0.7f, 0.0f, 1.0f, 0.01f, this),
	m_releaseModel(200.0f, 1.0f, 3000.0f, 1.0f, this)
{
}

void AdditiveHarmonic::playNote(NotePlayHandle* _n, SampleFrame* _working_buffer)
{
	const f_cnt_t fpp = Engine::audioEngine()->framesPerPeriod();
	const float sr = Engine::audioEngine()->outputSampleRate();
	float* phasePtr = reinterpret_cast<float*>(_n->m_pluginData);
	if (!phasePtr) { phasePtr = new float(0.0f); _n->m_pluginData = phasePtr; }
	float phase = *phasePtr;
	float freq = _n->frequency();
	float vol = _n->getVolume() / 127.0f * m_volumeModel.value();
	float atk = m_attackModel.value() / 1000.0f;
	float dec = m_decayModel.value() / 1000.0f;
	float sus = m_sustainModel.value();
	float rel = m_releaseModel.value() / 1000.0f;
	for (f_cnt_t i = 0; i < fpp; ++i)
	{
		float env = vol;
		_working_buffer[i][0] += std::sin(phase) * env * 0.2f;
		_working_buffer[i][1] += std::sin(phase) * env * 0.2f;
		phase += 2.0f * 3.14159265f * freq / sr;
		if (phase > 6.2831853f) phase -= 6.2831853f;
	}
	*phasePtr = phase;
}

void AdditiveHarmonic::saveSettings(QDomDocument& doc, QDomElement& elem)
{
	m_volumeModel.saveSettings(doc, elem, "volume");
}

void AdditiveHarmonic::loadSettings(const QDomElement& elem)
{
	m_volumeModel.loadSettings(elem, "volume");
}

gui::PluginView* AdditiveHarmonic::instantiateView(QWidget* _parent)
{
	return new gui::AdditiveHarmonicView(this, _parent);
}

namespace gui
{
AdditiveHarmonicView::AdditiveHarmonicView(Instrument* _instrument, QWidget* _parent) :
	InstrumentViewFixedSize(_instrument, _parent)
{
}
}

} // namespace lmms
