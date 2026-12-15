#include "ModRackControls.h"
#include "ModRack.h"

namespace lmms
{

ModRackControls::ModRackControls(ModRack* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_modeModel(0, 0, 3, this, tr("Mode")),
	m_rate_hzModel(440.0, 20.0, 20000.0, 1.0, this, tr("Rate (Hz)")),
	m_depthModel(0.5, 0.0, 1.0, 0.001, this, tr("Depth")),
	m_feedbackModel(0.5, 0.0, 1.0, 0.001, this, tr("Feedback")),
	m_stereo_phaseModel(0.0, 0.0, 1.0, 0.001, this, tr("Stereo Phase")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix"))
{
}

void ModRackControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_modeModel.saveSettings(doc, _this, "mode");
	m_rate_hzModel.saveSettings(doc, _this, "rate_hz");
	m_depthModel.saveSettings(doc, _this, "depth");
	m_feedbackModel.saveSettings(doc, _this, "feedback");
	m_stereo_phaseModel.saveSettings(doc, _this, "stereo_phase");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void ModRackControls::loadSettings(const QDomElement& _this)
{
	m_modeModel.loadSettings(_this, "mode");
	m_rate_hzModel.loadSettings(_this, "rate_hz");
	m_depthModel.loadSettings(_this, "depth");
	m_feedbackModel.loadSettings(_this, "feedback");
	m_stereo_phaseModel.loadSettings(_this, "stereo_phase");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
