#include "StereoImagerControls.h"
#include "StereoImager.h"

namespace lmms
{

StereoImagerControls::StereoImagerControls(StereoImagerEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_low_widthModel(0.5, 0.0, 1.0, 0.001, this, tr("Low Width")),
	m_mid_widthModel(0.5, 0.0, 1.0, 0.001, this, tr("Mid Width")),
	m_high_widthModel(0.5, 0.0, 1.0, 0.001, this, tr("High Width")),
	m_mono_bass_hzModel(200.0, 20.0, 1000.0, 1.0, this, tr("Mono Bass Hz")),
	m_haas_msModel(0.0, 0.0, 1000.0, 1.0, this, tr("Haas (ms)")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix")),
{
}

void StereoImagerControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_low_widthModel.saveSettings(doc, _this, "low_width");
	m_mid_widthModel.saveSettings(doc, _this, "mid_width");
	m_high_widthModel.saveSettings(doc, _this, "high_width");
	m_mono_bass_hzModel.saveSettings(doc, _this, "mono_bass_hz");
	m_haas_msModel.saveSettings(doc, _this, "haas_ms");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void StereoImagerControls::loadSettings(const QDomElement& _this)
{
	m_low_widthModel.loadSettings(_this, "low_width");
	m_mid_widthModel.loadSettings(_this, "mid_width");
	m_high_widthModel.loadSettings(_this, "high_width");
	m_mono_bass_hzModel.loadSettings(_this, "mono_bass_hz");
	m_haas_msModel.loadSettings(_this, "haas_ms");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
