#include "StemSeparatorControls.h"
#include "StemSeparator.h"
#include "StemSeparatorControlDialog.h"

namespace lmms
{

StemSeparatorControls::StemSeparatorControls(StemSeparator* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void StemSeparatorControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void StemSeparatorControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
