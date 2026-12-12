#include "ConvolutionReverbControls.h"
#include "ConvolutionReverb.h"
#include "ConvolutionReverbControlDialog.h"

namespace lmms
{

ConvolutionReverbControls::ConvolutionReverbControls(ConvolutionReverbEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_amountModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void ConvolutionReverbControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_amountModel.saveSettings(doc, parent, "amount");
}

void ConvolutionReverbControls::loadSettings(const QDomElement& parent)
{
	m_amountModel.loadSettings(parent, "amount");
}

} // namespace lmms
