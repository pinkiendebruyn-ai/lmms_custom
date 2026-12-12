#include "MultiBandCompControls.h"
#include "MultiBandComp.h"
#include "MultiBandCompControlDialog.h"

namespace lmms
{

MultiBandCompControls::MultiBandCompControls(MultiBandCompEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_amountModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void MultiBandCompControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_amountModel.saveSettings(doc, parent, "amount");
}

void MultiBandCompControls::loadSettings(const QDomElement& parent)
{
	m_amountModel.loadSettings(parent, "amount");
}

} // namespace lmms
