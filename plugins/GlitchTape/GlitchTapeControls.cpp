#include "GlitchTapeControls.h"
#include "GlitchTape.h"
#include "GlitchTapeControlDialog.h"

namespace lmms
{

GlitchTapeControls::GlitchTapeControls(GlitchTape* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void GlitchTapeControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void GlitchTapeControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
