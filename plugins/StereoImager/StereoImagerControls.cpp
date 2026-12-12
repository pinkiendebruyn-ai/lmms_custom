#include "StereoImagerControls.h"
#include "StereoImager.h"
#include "StereoImagerControlDialog.h"

namespace lmms
{

StereoImagerControls::StereoImagerControls(StereoImagerEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_amountModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void StereoImagerControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_amountModel.saveSettings(doc, parent, "amount");
}

void StereoImagerControls::loadSettings(const QDomElement& parent)
{
	m_amountModel.loadSettings(parent, "amount");
}

} // namespace lmms
