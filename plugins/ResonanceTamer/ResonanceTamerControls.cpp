#include "ResonanceTamerControls.h"
#include "ResonanceTamer.h"

namespace lmms
{

ResonanceTamerControls::ResonanceTamerControls(ResonanceTamer* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_focus_modeModel(0, 0, 1, this, tr("Focus Mode")),
	m_depthModel(0.5, 0.0, 1.0, 0.001, this, tr("Depth")),
	m_thresh_dbModel(0.0, -24.0, 0.0, 1.0, this, tr("Thresh (dB)")),
	m_q_sharpnessModel(0.5, 0.0, 2.0, 0.1, this, tr("Q Sharpness")),
	m_speedModel(0.5, 0.0, 2.0, 0.1, this, tr("Speed")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix"))
{
}

void ResonanceTamerControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_focus_modeModel.saveSettings(doc, _this, "focus_mode");
	m_depthModel.saveSettings(doc, _this, "depth");
	m_thresh_dbModel.saveSettings(doc, _this, "thresh_db");
	m_q_sharpnessModel.saveSettings(doc, _this, "q_sharpness");
	m_speedModel.saveSettings(doc, _this, "speed");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void ResonanceTamerControls::loadSettings(const QDomElement& _this)
{
	m_focus_modeModel.loadSettings(_this, "focus_mode");
	m_depthModel.loadSettings(_this, "depth");
	m_thresh_dbModel.loadSettings(_this, "thresh_db");
	m_q_sharpnessModel.loadSettings(_this, "q_sharpness");
	m_speedModel.loadSettings(_this, "speed");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
