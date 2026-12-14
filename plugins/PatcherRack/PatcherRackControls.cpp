#include "PatcherRackControls.h"
#include "PatcherRack.h"
#include "PatcherRackControlDialog.h"

namespace lmms
{

PatcherRackControls::PatcherRackControls(PatcherRack* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void PatcherRackControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void PatcherRackControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
