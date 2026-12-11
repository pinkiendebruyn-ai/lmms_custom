#include "AcidShaperControls.h"
#include "AcidShaper.h"
#include "AcidShaperControlDialog.h"

namespace lmms
{

AcidShaperControls::AcidShaperControls(AcidShaperEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_amountModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void AcidShaperControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_amountModel.saveSettings(doc, parent, "amount");
}

void AcidShaperControls::loadSettings(const QDomElement& parent)
{
	m_amountModel.loadSettings(parent, "amount");
}

} // namespace lmms
