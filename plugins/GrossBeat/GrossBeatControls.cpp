#include "GrossBeatControls.h"
#include "GrossBeat.h"

namespace lmms
{

GrossBeatControls::GrossBeatControls(GrossBeat* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_time_presetModel(0, 0, 3, this, tr("Time Preset")),
	m_gate_presetModel(0, 0, 15, this, tr("Gate Preset")),
	m_time_amtModel(0.5, 0.0, 1.0, 0.001, this, tr("Time Amt")),
	m_vol_amtModel(0.5, 0.0, 1.0, 0.001, this, tr("Vol Amt")),
	m_smooth_msModel(0.0, 0.0, 500.0, 1.0, this, tr("Smooth (ms)")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix"))
{
}

void GrossBeatControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_time_presetModel.saveSettings(doc, _this, "time_preset");
	m_gate_presetModel.saveSettings(doc, _this, "gate_preset");
	m_time_amtModel.saveSettings(doc, _this, "time_amt");
	m_vol_amtModel.saveSettings(doc, _this, "vol_amt");
	m_smooth_msModel.saveSettings(doc, _this, "smooth_ms");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void GrossBeatControls::loadSettings(const QDomElement& _this)
{
	m_time_presetModel.loadSettings(_this, "time_preset");
	m_gate_presetModel.loadSettings(_this, "gate_preset");
	m_time_amtModel.loadSettings(_this, "time_amt");
	m_vol_amtModel.loadSettings(_this, "vol_amt");
	m_smooth_msModel.loadSettings(_this, "smooth_ms");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
