#include "HarmonicExciterControls.h"
#include "HarmonicExciter.h"

namespace lmms
{

HarmonicExciterControls::HarmonicExciterControls(HarmonicExciter* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_air_hzModel(1000.0, 20.0, 1000.0, 1.0, this, tr("Air (Hz)")),
	m_even_harmModel(0.5, 0.0, 1.0, 0.001, this, tr("Even Harm")),
	m_odd_harmModel(0.5, 0.0, 1.0, 0.001, this, tr("Odd Harm")),
	m_sub_punchModel(0.5, 0.0, 1.0, 0.001, this, tr("Sub Punch")),
	m_air_widthModel(0.5, 0.0, 1.0, 0.001, this, tr("Air Width")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix"))
{
}

void HarmonicExciterControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_air_hzModel.saveSettings(doc, _this, "air_hz");
	m_even_harmModel.saveSettings(doc, _this, "even_harm");
	m_odd_harmModel.saveSettings(doc, _this, "odd_harm");
	m_sub_punchModel.saveSettings(doc, _this, "sub_punch");
	m_air_widthModel.saveSettings(doc, _this, "air_width");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void HarmonicExciterControls::loadSettings(const QDomElement& _this)
{
	m_air_hzModel.loadSettings(_this, "air_hz");
	m_even_harmModel.loadSettings(_this, "even_harm");
	m_odd_harmModel.loadSettings(_this, "odd_harm");
	m_sub_punchModel.loadSettings(_this, "sub_punch");
	m_air_widthModel.loadSettings(_this, "air_width");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
