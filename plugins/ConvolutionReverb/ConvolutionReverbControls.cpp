#include "ConvolutionReverbControls.h"
#include "ConvolutionReverb.h"

namespace lmms
{

ConvolutionReverbControls::ConvolutionReverbControls(ConvolutionReverbEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_modeModel(0, 0, 1, this, tr("Mode")),
	m_decayModel(2.0, 0.0, 10.0, 0.1, this, tr("Decay (s)")),
	m_predelayModel(0.2, 0.0, 1.0, 0.01, this, tr("Predelay (s)")),
	m_dampModel(0.5, 0.0, 1.0, 0.001, this, tr("Damp")),
	m_widthModel(1.0, 0.0, 1.0, 0.001, this, tr("Width")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix")),
{
}

void ConvolutionReverbControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_modeModel.saveSettings(doc, _this, "mode");
	m_decayModel.saveSettings(doc, _this, "decay");
	m_predelayModel.saveSettings(doc, _this, "predelay");
	m_dampModel.saveSettings(doc, _this, "damp");
	m_widthModel.saveSettings(doc, _this, "width");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void ConvolutionReverbControls::loadSettings(const QDomElement& _this)
{
	m_modeModel.loadSettings(_this, "mode");
	m_decayModel.loadSettings(_this, "decay");
	m_predelayModel.loadSettings(_this, "predelay");
	m_dampModel.loadSettings(_this, "damp");
	m_widthModel.loadSettings(_this, "width");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
