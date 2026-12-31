#include "DrumSynthPro.h"
#include "InstrumentTrack.h"
#include "Song.h"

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

namespace lmms
{

extern "C"
{
Plugin::Descriptor PLUGIN_EXPORT drumsynthpro_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"DrumSynthPro",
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
	return new DrumSynthPro( static_cast<InstrumentTrack *>( m ) );
}
}

DrumSynthPro::DrumSynthPro(InstrumentTrack* _instrument_track) :
	Instrument(_instrument_track, &drumsynthpro_plugin_descriptor),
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
	m_tuneModel(0.0f, -12.0f, 12.0f, 0.5f, this),
	m_snapModel(0.5f, 0.0f, 1.0f, 0.01f, this)
{
}

void DrumSynthPro::playNote(NotePlayHandle* _n, SampleFrame* _working_buffer)
{
	const f_cnt_t fpp = Engine::audioEngine()->framesPerPeriod();
	const float sr = Engine::audioEngine()->outputSampleRate();
	float* phasePtr = reinterpret_cast<float*>(_n->m_pluginData);
	if (!phasePtr) { phasePtr = new float(0.0f); _n->m_pluginData = phasePtr; }
	float phase = *phasePtr;
	float freq = _n->frequency();
	float detune = m_detuneModel.value();
	float width = m_widthModel.value();
	float cutoff = m_cutoffModel.value();
	float res = m_resModel.value();
	float envAmt = m_envAmtModel.value();
	float drive = m_driveModel.value();
	float vel = _n->getVolume() / 127.0f;
	float vol = vel * m_volumeModel.value();
	float atk = m_attackModel.value() / 1000.0f;
	float dec = m_decayModel.value() / 1000.0f;
	float sus = m_sustainModel.value();
	float detunedFreq = freq * std::pow(2.0f, detune / 12.0f);
	float tune = m_tuneModel.value();
	float pitch_mult = std::pow(2.0f, tune / 12.0f);
	detunedFreq = detunedFreq * pitch_mult;
	float step = 2.0f * 3.14159265358979323846f * detunedFreq / sr;
	int delay_samples = 0;
	float snap = m_snapModel.value();
	{
		int bpm = Engine::getSong()->getTempo();
		if (bpm <= 0) bpm = 120;
		double t_req = 0.0;
		double t_now = 0.0;
		if (snap > 0.0) {
			double grid_sec;
			if (snap < 0.34) { grid_sec = (60.0 / bpm) / 8.0; }
			else if (snap < 0.67) { grid_sec = (60.0 / bpm) / 4.0; }
			else { grid_sec = (60.0 / bpm) / 2.0; }
			double t_grid = std::round(t_req / grid_sec) * grid_sec;
			double t_snapped = t_req + snap * (t_grid - t_req);
			delay_samples = std::max(0, (int)std::llround((t_snapped - t_now) * sr));
		}
	}
	float hp_prev = 0.0f;
	float w_prev = 0.0f;
	float fc_snap = std::clamp(1800.0f * std::pow(2.0f, tune / 24.0f), 20.0f, sr * 0.45f);
	float rc = 1.0f / (2.0f * 3.14159265358979323846f * fc_snap);
	float dt_s = 1.0f / sr;
	float a_hp = rc / (rc + dt_s);
	for (f_cnt_t i = 0; i < fpp; ++i)
	{
		if (static_cast<int>(i) < delay_samples) {
			_working_buffer[i][0] += 0.0f;
			_working_buffer[i][1] += 0.0f;
			continue;
		}
		float t_local = static_cast<float>(i - delay_samples) / sr;
		float t = static_cast<float>(i) / static_cast<float>(std::max<f_cnt_t>(1, fpp));
		float e = vol;
		if (t < atk) { e = vol * (t / std::max(atk, 0.0001f)); }
		else if (t < atk + dec) { e = vol * (1.0f - envAmt * envAmt * ((t - atk) / std::max(dec, 0.0001f))) * sus + vol * sus * envAmt * envAmt; }
		else { e = vol * sus; }
		static float z1 = 0.0f;
		float cutoff_scaled = cutoff * std::pow(2.0f, tune / 24.0f);
		float fc = std::min(cutoff_scaled, sr * 0.49f);
		float c = 2.0f * std::sin(3.14159265358979323846f * fc / sr);
		float raw = std::sin(phase);
		z1 += c * (raw - z1);
		z1 = std::max(-1.0f, std::min(1.0f, z1));
		float out = z1 * e * (1.0f + res * 0.5f);
		out = std::tanh(out * (1.0f + drive));
		if (snap > 0.0) {
			// beater burst
			unsigned int rng_state = static_cast<unsigned int>(i * 2654435761u + 12345u);
			rng_state = rng_state * 1664525u + 1013904223u;
			float w = 2.0f * (static_cast<float>((rng_state >> 8) & 0xFFFFFF) / 16777215.0f) - 1.0f;
			float hp = a_hp * (hp_prev + w - w_prev);
			w_prev = w;
			float snap_env = std::exp(-t_local / 0.004f);
			float snap_sig = hp * snap_env * (snap * 0.55f * vel);
			out += snap_sig;
		}
		out = std::max(-1.0f, std::min(1.0f, out));
		float left = out * (1.0f - width * 0.5f);
		float right = out * (1.0f + width * 0.5f);
		_working_buffer[i][0] += left;
		_working_buffer[i][1] += right;
		phase += step;
		if (phase > 6.283185307179586f) phase -= 6.283185307179586f;
	}
	*phasePtr = phase;
}

void DrumSynthPro::saveSettings(QDomDocument& doc, QDomElement& elem)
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
	m_tuneModel.saveSettings(doc, elem, "tune");
	m_snapModel.saveSettings(doc, elem, "snap");
}

void DrumSynthPro::loadSettings(const QDomElement& elem)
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
	m_tuneModel.loadSettings(elem, "tune");
	m_snapModel.loadSettings(elem, "snap");
}

gui::PluginView* DrumSynthPro::instantiateView(QWidget* _parent)
{
	return new gui::DrumSynthProView(this, _parent);
}

namespace gui
{
DrumSynthProView::DrumSynthProView(Instrument* _instrument, QWidget* _parent) :
	InstrumentViewFixedSize(_instrument, _parent)
{
	auto* inst = static_cast<DrumSynthPro*>(_instrument);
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
	row(tr("Tune"), &inst->m_tuneModel, KnobType::Bright26, tr("Semitones"));
	row(tr("Snap"), &inst->m_snapModel, KnobType::Bright26, tr("Grid snap"));

	tl->addStretch();
	setLayout(tl);
	tl->setSizeConstraint(QLayout::SetFixedSize);
}} // namespace gui

} // namespace lmms
