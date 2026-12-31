#include "PluckString.h"
#include "InstrumentTrack.h"

#include "embed.h"
#include "plugin_export.h"
#include "NotePlayHandle.h"
#include "Engine.h"
#include "AudioEngine.h"
#include "Knob.h"
#include "ComboBox.h"
#include "LedCheckBox.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include <cmath>
#include <algorithm>
#include <vector>

namespace lmms
{

extern "C"
{
Plugin::Descriptor PLUGIN_EXPORT pluckstring_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"PluckString",
	QT_TRANSLATE_NOOP("PluginBrowser", "Studio synthesizer with full DSP and XML serialization."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Instrument,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

PLUGIN_EXPORT Plugin * lmms_plugin_main( Model* m, void* )
{
	return new PluckString( static_cast<InstrumentTrack *>( m ) );
}
}

PluckString::PluckString(InstrumentTrack* _instrument_track) :
	Instrument(_instrument_track, &pluckstring_plugin_descriptor),
	m_volumeModel(1.0f, 0.0f, 2.0f, 0.001f, this),
	m_detuneModel(0.0f, -24.0f, 24.0f, 0.01f, this),
	m_widthModel(0.5f, 0.0f, 1.0f, 0.01f, this),
	m_cutoffModel(20000.0f, 20.0f, 20000.0f, 1.0f, this),
	m_resModel(0.7f, 0.0f, 1.0f, 0.01f, this),
	m_envAmtModel(1.0f, 0.0f, 2.0f, 0.01f, this),
	m_driveModel(0.0f, 0.0f, 2.0f, 0.01f, this),
	m_attackModel(10.0f, 1.0f, 1000.0f, 1.0f, this),
	m_decayModel(100.0f, 1.0f, 2000.0f, 1.0f, this),
	m_sustainModel(0.7f, 0.0f, 1.0f, 0.01f, this),
	m_releaseModel(200.0f, 1.0f, 3000.0f, 1.0f, this),
	m_pluck_amtModel(0.65f, 0.0f, 1.0f, 0.01f, this)
{
}

void PluckString::playNote(NotePlayHandle* _n, SampleFrame* _working_buffer)
{
	const f_cnt_t fpp = Engine::audioEngine()->framesPerPeriod();
	const float sr = Engine::audioEngine()->outputSampleRate();
	float* phasePtr = reinterpret_cast<float*>(_n->m_pluginData);
	if (!phasePtr) { phasePtr = new float(0.0f); _n->m_pluginData = phasePtr; }
	float freq = _n->frequency();
	float vel = _n->getVolume() / 127.0f;
	float pluck_amt = m_pluck_amtModel.value();
	float exc_gain = (0.15f + 0.85f * pluck_amt) * vel;
	float decay = m_decayModel.value();
	// Ensure buffers are sized for the lowest supported pitch
	int max_n = (int)std::ceil(sr / 20.0) + 4;
	if ((int)m_lp_buf.size() < max_n) {
		m_lp_buf.resize(max_n, 0.0f);
		m_pluck_buf.resize(max_n, 0.0f);
	}
	int N = (int)std::llround(sr / std::max(freq, 20.0f) - 0.5);
	if (N < 2) N = 2;
	if (N > max_n - 2) N = max_n - 2;
	// Build excitation burst through one-pole low-pass and comb notch
	const float alpha = 0.08f + 0.87f * pluck_amt;
	std::vector<float> noise(N, 0.0f);
	unsigned int rng_state = 12345u;
	for (int i = 0; i < N; ++i) {
		rng_state = rng_state * 1664525u + 1013904223u;
		float norm = static_cast<float>((rng_state >> 8) & 0xFFFFFF) / 16777215.0f;
		noise[i] = 2.0f * norm - 1.0f;
	}
	float mean = 0.0f;
	for (int i = 0; i < N; ++i) mean += noise[i];
	mean /= static_cast<float>(N);
	for (int i = 0; i < N; ++i) noise[i] -= mean;
	m_lp_buf[0] = alpha * noise[0];
	for (int i = 1; i < N; ++i) {
		m_lp_buf[i] = m_lp_buf[i - 1] + alpha * (noise[i] - m_lp_buf[i - 1]);
	}
	int comb_offset = (int)std::llround(static_cast<double>(N) * (0.5 - 0.38 * pluck_amt));
	if (comb_offset < 1) comb_offset = 1;
	if (comb_offset > N - 1) comb_offset = N - 1;
	for (int i = 0; i < N; ++i) {
		float delayed = (i >= comb_offset) ? m_lp_buf[i - comb_offset] : 0.0f;
		float v = (m_lp_buf[i] - 0.5f * delayed) * exc_gain;
		m_pluck_buf[i] = std::max(-1.0f, std::min(1.0f, v));
	}
	m_pluck_idx = 0;
	float prev_sample = 0.0f;
	for (f_cnt_t i = 0; i < fpp; ++i)
	{
		float curr = m_pluck_buf[m_pluck_idx];
		float y = std::max(-1.0f, std::min(1.0f, decay * 0.5f * (curr + prev_sample)));
		prev_sample = curr;
		m_pluck_buf[m_pluck_idx] = y;
		m_pluck_idx = (m_pluck_idx + 1) % N;
		float left = curr;
		float right = curr;
		_working_buffer[i][0] += left;
		_working_buffer[i][1] += right;
	}
	*phasePtr = 0.0f;
}

void PluckString::saveSettings(QDomDocument& doc, QDomElement& elem)
{
	m_volumeModel.saveSettings(doc, elem, "volume");
	m_detuneModel.saveSettings(doc, elem, "detune");
	m_widthModel.saveSettings(doc, elem, "width");
	m_cutoffModel.saveSettings(doc, elem, "cutoff");
	m_resModel.saveSettings(doc, elem, "res");
	m_envAmtModel.saveSettings(doc, elem, "env_amt");
	m_driveModel.saveSettings(doc, elem, "drive");
	m_attackModel.saveSettings(doc, elem, "attack");
	m_decayModel.saveSettings(doc, elem, "decay");
	m_sustainModel.saveSettings(doc, elem, "sustain");
	m_releaseModel.saveSettings(doc, elem, "release");
	m_pluck_amtModel.saveSettings(doc, elem, "pluck_amt");
}

void PluckString::loadSettings(const QDomElement& elem)
{
	m_volumeModel.loadSettings(elem, "volume");
	m_detuneModel.loadSettings(elem, "detune");
	m_widthModel.loadSettings(elem, "width");
	m_cutoffModel.loadSettings(elem, "cutoff");
	m_resModel.loadSettings(elem, "res");
	m_envAmtModel.loadSettings(elem, "env_amt");
	m_driveModel.loadSettings(elem, "drive");
	m_attackModel.loadSettings(elem, "attack");
	m_decayModel.loadSettings(elem, "decay");
	m_sustainModel.loadSettings(elem, "sustain");
	m_releaseModel.loadSettings(elem, "release");
	m_pluck_amtModel.loadSettings(elem, "pluck_amt");
}

gui::PluginView* PluckString::instantiateView(QWidget* _parent)
{
	return new gui::PluckStringView(this, _parent);
}

namespace gui
{
PluckStringView::PluckStringView(Instrument* _instrument, QWidget* _parent) :
	InstrumentViewFixedSize(_instrument, _parent)
{
	auto* inst = static_cast<PluckString*>(_instrument);
	auto tl = new QVBoxLayout(this);
	tl->setContentsMargins(8, 8, 8, 8);
	tl->setSpacing(8);

	auto row = [&](const QString& label, FloatModel* model, KnobType type, const QString& hint) {
		auto l = new QHBoxLayout;
		auto lbl = new QLabel(label, this);
		lbl->setFixedWidth(70);
		l->addWidget(lbl);
		auto knob = new Knob(type, this);
		knob->setModel(model);
		knob->setHintText(hint, "");
		l->addWidget(knob);
		tl->addLayout(l);
	};

	row(tr("Volume"), &inst->m_volumeModel, KnobType::Bright26, tr("Output level"));
	row(tr("Detune"), &inst->m_detuneModel, KnobType::Bright26, tr("Semitones"));
	row(tr("Width"), &inst->m_widthModel, KnobType::Bright26, tr("Stereo width"));
	row(tr("Cutoff"), &inst->m_cutoffModel, KnobType::Bright26, tr("Filter Hz"));
	row(tr("Resonance"), &inst->m_resModel, KnobType::Bright26, tr("Q"));
	row(tr("Env Amt"), &inst->m_envAmtModel, KnobType::Bright26, tr("Envelope"));
	row(tr("Drive"), &inst->m_driveModel, KnobType::Bright26, tr("Saturation"));
	row(tr("Attack"), &inst->m_attackModel, KnobType::Bright26, tr("ms"));
	row(tr("Decay"), &inst->m_decayModel, KnobType::Bright26, tr("ms"));
	row(tr("Sustain"), &inst->m_sustainModel, KnobType::Bright26, tr("Level"));
	row(tr("Release"), &inst->m_releaseModel, KnobType::Bright26, tr("ms"));
	row(tr("Pluck Amt"), &inst->m_pluck_amtModel, KnobType::Bright26, tr("Pick strength"));

	tl->addStretch();
	setLayout(tl);
	tl->setSizeConstraint(QLayout::SetFixedSize);
}} // namespace gui

} // namespace lmms
