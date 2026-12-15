#include "MultiBandCompControls.h"
#include "MultiBandComp.h"

namespace lmms
{

MultiBandCompControls::MultiBandCompControls(MultiBandCompEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_low_xoverModel(500.0, 0.0, 2000.0, 1.0, this, tr("Low Xover (Hz)")),
	m_high_xoverModel(5000.0, 0.0, 20000.0, 1.0, this, tr("High Xover (Hz)")),
	m_down_amtModel(0.5, 0.0, 1.0, 0.001, this, tr("Down Amt")),
	m_up_amtModel(0.5, 0.0, 1.0, 0.001, this, tr("Up Amt")),
	m_low_gainModel(0.8, 0.0, 1.0, 0.001, this, tr("Low Gain")),
	m_mid_gainModel(1.0, 0.0, 1.0, 0.001, this, tr("Mid Gain")),
	m_high_gainModel(1.0, 0.0, 1.0, 0.001, this, tr("High Gain")),
	m_sidechain_chModel(0, 0, 63, this, tr("Sidechain Ch")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix")),
{
}

void MultiBandCompControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_low_xoverModel.saveSettings(doc, _this, "low_xover");
	m_high_xoverModel.saveSettings(doc, _this, "high_xover");
	m_down_amtModel.saveSettings(doc, _this, "down_amt");
	m_up_amtModel.saveSettings(doc, _this, "up_amt");
	m_low_gainModel.saveSettings(doc, _this, "low_gain");
	m_mid_gainModel.saveSettings(doc, _this, "mid_gain");
	m_high_gainModel.saveSettings(doc, _this, "high_gain");
	m_sidechain_chModel.saveSettings(doc, _this, "sidechain_ch");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void MultiBandCompControls::loadSettings(const QDomElement& _this)
{
	m_low_xoverModel.loadSettings(_this, "low_xover");
	m_high_xoverModel.loadSettings(_this, "high_xover");
	m_down_amtModel.loadSettings(_this, "down_amt");
	m_up_amtModel.loadSettings(_this, "up_amt");
	m_low_gainModel.loadSettings(_this, "low_gain");
	m_mid_gainModel.loadSettings(_this, "mid_gain");
	m_high_gainModel.loadSettings(_this, "high_gain");
	m_sidechain_chModel.loadSettings(_this, "sidechain_ch");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
