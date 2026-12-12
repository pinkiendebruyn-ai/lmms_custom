#include "TapeDelayControls.h"
#include "TapeDelay.h"
#include "TapeDelayControlDialog.h"

namespace lmms
{

TapeDelayControls::TapeDelayControls(TapeDelay* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void TapeDelayControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void TapeDelayControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
