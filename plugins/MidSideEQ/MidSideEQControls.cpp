#include "MidSideEQControls.h"
#include "MidSideEQ.h"

namespace lmms
{

MidSideEQControls::MidSideEQControls(MidSideEQ* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_routing_modeModel(0, 0, 2, this, tr("Routing Mode")),
	m_low_cut_hzModel(100.0, 20.0, 2000.0, 1.0, this, tr("Low Cut (Hz)")),
	m_low_shelf_dbModel(0.0, -24.0, 24.0, 1.0, this, tr("Low Shelf (dB)")),
	m_low_mid_dbModel(0.0, -6.0, 6.0, 0.1, this, tr("Low Mid (dB)")),
	m_high_mid_dbModel(0.0, -6.0, 6.0, 0.1, this, tr("High Mid (dB)")),
	m_high_shelf_dbModel(0.0, -24.0, 24.0, 1.0, this, tr("High Shelf (dB)")),
	m_high_cut_hzModel(5000.0, 2000.0, 20000.0, 1.0, this, tr("High Cut (Hz)")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix"))
{
}

void MidSideEQControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_routing_modeModel.saveSettings(doc, _this, "routing_mode");
	m_low_cut_hzModel.saveSettings(doc, _this, "low_cut_hz");
	m_low_shelf_dbModel.saveSettings(doc, _this, "low_shelf_db");
	m_low_mid_dbModel.saveSettings(doc, _this, "low_mid_db");
	m_high_mid_dbModel.saveSettings(doc, _this, "high_mid_db");
	m_high_shelf_dbModel.saveSettings(doc, _this, "high_shelf_db");
	m_high_cut_hzModel.saveSettings(doc, _this, "high_cut_hz");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void MidSideEQControls::loadSettings(const QDomElement& _this)
{
	m_routing_modeModel.loadSettings(_this, "routing_mode");
	m_low_cut_hzModel.loadSettings(_this, "low_cut_hz");
	m_low_shelf_dbModel.loadSettings(_this, "low_shelf_db");
	m_low_mid_dbModel.loadSettings(_this, "low_mid_db");
	m_high_mid_dbModel.loadSettings(_this, "high_mid_db");
	m_high_shelf_dbModel.loadSettings(_this, "high_shelf_db");
	m_high_cut_hzModel.loadSettings(_this, "high_cut_hz");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
