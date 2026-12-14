#include "CosmicHallControls.h"
#include "CosmicHall.h"
#include "CosmicHallControlDialog.h"

namespace lmms
{

CosmicHallControls::CosmicHallControls(CosmicHall* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void CosmicHallControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void CosmicHallControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
