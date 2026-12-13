#include "VocalTuneControls.h"
#include "VocalTune.h"
#include "VocalTuneControlDialog.h"

namespace lmms
{

VocalTuneControls::VocalTuneControls(VocalTune* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void VocalTuneControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void VocalTuneControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
