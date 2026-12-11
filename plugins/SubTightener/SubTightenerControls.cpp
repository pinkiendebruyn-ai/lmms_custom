#include "SubTightenerControls.h"
#include "SubTightener.h"
#include "SubTightenerControlDialog.h"

namespace lmms
{

SubTightenerControls::SubTightenerControls(SubTightenerEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_amountModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void SubTightenerControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_amountModel.saveSettings(doc, parent, "amount");
}

void SubTightenerControls::loadSettings(const QDomElement& parent)
{
	m_amountModel.loadSettings(parent, "amount");
}

} // namespace lmms
