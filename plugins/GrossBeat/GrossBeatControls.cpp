#include "GrossBeatControls.h"
#include "GrossBeat.h"
#include "GrossBeatControlDialog.h"

namespace lmms
{

GrossBeatControls::GrossBeatControls(GrossBeat* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void GrossBeatControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void GrossBeatControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
