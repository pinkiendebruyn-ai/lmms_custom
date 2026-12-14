#include "VocoderProControls.h"
#include "VocoderPro.h"
#include "VocoderProControlDialog.h"

namespace lmms
{

VocoderProControls::VocoderProControls(VocoderPro* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void VocoderProControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void VocoderProControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
