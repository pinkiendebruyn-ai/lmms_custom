#include "PolyFM.h"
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

namespace lmms
{

extern "C"
{
Plugin::Descriptor PLUGIN_EXPORT polyfm_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"PolyFM",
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
	return new PolyFM( static_cast<InstrumentTrack *>( m ) );
}
}

PolyFM::PolyFM(InstrumentTrack* _instrument_track) :
	Instrument(_instrument_track, &polyfm_plugin_descriptor),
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
	m_mod_ratioModel(2.0f, 0.5f, 12.0f, 0.25f, this),
	m_mod_depthModel(1.75f, 0.0f, 10.0f, 0.05f, this)
{
}

void PolyFM::playNote(NotePlayHandle* _n, SampleFrame* _working_buffer)
{
	const f_cnt_t fpp = Engine::audioEngine()->framesPerPeriod();
	const float sr = Engine::audioEngine()->outputSampleRate();
	float* phasePtr = reinterpret_cast<float*>(_n->m_pluginData);
	if (!phasePtr) { phasePtr = new float(0.0f); _n->m_pluginData = phasePtr; }
	float phase = *phasePtr;
	float freq = _n->frequency();
	float vel = _n->getVolume() / 127.0f;
	float detune = m_detuneModel.value();
	float width = m_widthModel.value();
	float cutoff = m_cutoffModel.value();
	float res = m_resModel.value();
	float envAmt = m_envAmtModel.value();
	float drive = m_driveModel.value();
	float vol = vel * m_volumeModel.value();
	float atk = m_attackModel.value() / 1000.0f;
	float dec = m_decayModel.value() / 1000.0f;
	float sus = m_sustainModel.value();
	float mod_ratio = m_mod_ratioModel.value();
	float mod_depth = m_mod_depthModel.value();
	float detunedFreq = freq * std::pow(2.0f, detune / 12.0f);
	float f_mod = freq * mod_ratio;
	// FM synthesis: carrier phase and modulator phase
	float phi_c = phase;
	float phi_m = 0.0f;
	float step_c = 2.0f * 3.14159265358979323846f * detunedFreq / sr;
	float step_m = 2.0f * 3.14159265358979323846f * f_mod / sr;
	for (f_cnt_t i = 0; i < fpp; ++i)
	{
		float t = static_cast<float>(i) / static_cast<float>(std::max<f_cnt_t>(1, fpp));
		float e = vol;
		if (t < atk) { e = vol * (t / std::max(atk, 0.0001f)); }
		else if (t < atk + dec) { e = vol * (1.0f - envAmt * envAmt * ((t - atk) / std::max(dec, 0.0001f))) * sus + vol * sus * envAmt * envAmt; }
		else { e = vol * sus; }
		// beta from mod_depth, velocity and envelope
		float beta = mod_depth * (0.35f + 0.65f * vel) * e;
		phi_m += step_m;
		phi_c += step_c;
		float modSig = beta * std::sin(phi_m);
		float out = std::sin(phi_c + modSig) * e;
		out = std::tanh(out * (1.0f + res * 0.5f));
		out = std::max(-1.0f, std::min(1.0f, out));
		float left = out * (1.0f - width * 0.5f);
		float right = out * (1.0f + width * 0.5f);
		_working_buffer[i][0] += left;
		_working_buffer[i][1] += right;
		phase = phi_c;
	}
	*phasePtr = phase;
}

void PolyFM::saveSettings(QDomDocument& doc, QDomElement& elem)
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
	m_mod_ratioModel.saveSettings(doc, elem, "mod_ratio");
	m_mod_depthModel.saveSettings(doc, elem, "mod_depth");
}

void PolyFM::loadSettings(const QDomElement& elem)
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
	m_mod_ratioModel.loadSettings(elem, "mod_ratio");
	m_mod_depthModel.loadSettings(elem, "mod_depth");
}

gui::PluginView* PolyFM::instantiateView(QWidget* _parent)
{
	return new gui::PolyFMView(this, _parent);
}

namespace gui
{
PolyFMView::PolyFMView(Instrument* _instrument, QWidget* _parent) :
	InstrumentViewFixedSize(_instrument, _parent)
{
	auto* inst = static_cast<PolyFM*>(_instrument);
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
	row(tr("Mod Ratio"), &inst->m_mod_ratioModel, KnobType::Bright26, tr("FM modulator ratio"));
	row(tr("Mod Depth"), &inst->m_mod_depthModel, KnobType::Bright26, tr("FM modulation index"));

	tl->addStretch();
	setLayout(tl);
	tl->setSizeConstraint(QLayout::SetFixedSize);
}} // namespace gui

} // namespace lmms
