#include "RavePumpControls.h"
#include "RavePump.h"
#include "RavePumpControlDialog.h"

namespace lmms
{

RavePumpControls::RavePumpControls(RavePumpEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_amountModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void RavePumpControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_amountModel.saveSettings(doc, parent, "amount");
}

void RavePumpControls::loadSettings(const QDomElement& parent)
{
	m_amountModel.loadSettings(parent, "amount");
}

} // namespace lmms
