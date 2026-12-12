#include "FormantSpaceControls.h"
#include "FormantSpace.h"
#include "FormantSpaceControlDialog.h"

namespace lmms
{

FormantSpaceControls::FormantSpaceControls(FormantSpaceEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_amountModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void FormantSpaceControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_amountModel.saveSettings(doc, parent, "amount");
}

void FormantSpaceControls::loadSettings(const QDomElement& parent)
{
	m_amountModel.loadSettings(parent, "amount");
}

} // namespace lmms
