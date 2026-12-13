#include "AmpCabSimControls.h"
#include "AmpCabSim.h"
#include "AmpCabSimControlDialog.h"

namespace lmms
{

AmpCabSimControls::AmpCabSimControls(AmpCabSim* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void AmpCabSimControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void AmpCabSimControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
