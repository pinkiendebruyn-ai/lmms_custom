#include "MasterStripControls.h"
#include "MasterStrip.h"
#include "MasterStripControlDialog.h"

namespace lmms
{

MasterStripControls::MasterStripControls(MasterStripEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_amountModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void MasterStripControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_amountModel.saveSettings(doc, parent, "amount");
}

void MasterStripControls::loadSettings(const QDomElement& parent)
{
	m_amountModel.loadSettings(parent, "amount");
}

} // namespace lmms
