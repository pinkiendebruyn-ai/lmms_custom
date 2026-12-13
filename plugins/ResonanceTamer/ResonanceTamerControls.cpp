#include "ResonanceTamerControls.h"
#include "ResonanceTamer.h"
#include "ResonanceTamerControlDialog.h"

namespace lmms
{

ResonanceTamerControls::ResonanceTamerControls(ResonanceTamer* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void ResonanceTamerControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void ResonanceTamerControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
