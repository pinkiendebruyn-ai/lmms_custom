#include "WaveCandyControls.h"
#include "WaveCandy.h"
#include "WaveCandyControlDialog.h"

namespace lmms
{

WaveCandyControls::WaveCandyControls(WaveCandy* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void WaveCandyControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void WaveCandyControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
