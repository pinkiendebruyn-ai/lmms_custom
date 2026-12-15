#include "StemSeparatorControls.h"
#include "StemSeparator.h"

namespace lmms
{

StemSeparatorControls::StemSeparatorControls(StemSeparator* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_bass_gainModel(1.0, 0.0, 2.0, 0.01, this, tr("Bass Gain")),
	m_vocal_gainModel(1.0, 0.0, 2.0, 0.01, this, tr("Vocal Gain")),
	m_drums_gainModel(1.0, 0.0, 2.0, 0.01, this, tr("Drums Gain")),
	m_other_gainModel(1.0, 0.0, 2.0, 0.01, this, tr("Other Gain")),
	m_xover_hzModel(160.0, 80.0, 350.0, 1.0, this, tr("Xover (Hz)")),
	m_mixModel(1.0, 0.0, 1.0, 0.001, this, tr("Mix"))
{
}

void StemSeparatorControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_bass_gainModel.saveSettings(doc, _this, "bass_gain");
	m_vocal_gainModel.saveSettings(doc, _this, "vocal_gain");
	m_drums_gainModel.saveSettings(doc, _this, "drums_gain");
	m_other_gainModel.saveSettings(doc, _this, "other_gain");
	m_xover_hzModel.saveSettings(doc, _this, "xover_hz");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void StemSeparatorControls::loadSettings(const QDomElement& _this)
{
	m_bass_gainModel.loadSettings(_this, "bass_gain");
	m_vocal_gainModel.loadSettings(_this, "vocal_gain");
	m_drums_gainModel.loadSettings(_this, "drums_gain");
	m_other_gainModel.loadSettings(_this, "other_gain");
	m_xover_hzModel.loadSettings(_this, "xover_hz");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
