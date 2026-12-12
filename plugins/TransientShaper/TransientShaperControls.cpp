#include "TransientShaperControls.h"
#include "TransientShaper.h"
#include "TransientShaperControlDialog.h"

namespace lmms
{

TransientShaperControls::TransientShaperControls(TransientShaperEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_amountModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void TransientShaperControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_amountModel.saveSettings(doc, parent, "amount");
}

void TransientShaperControls::loadSettings(const QDomElement& parent)
{
	m_amountModel.loadSettings(parent, "amount");
}

} // namespace lmms
