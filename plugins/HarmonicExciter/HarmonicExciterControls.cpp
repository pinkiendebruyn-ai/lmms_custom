#include "HarmonicExciterControls.h"
#include "HarmonicExciter.h"
#include "HarmonicExciterControlDialog.h"

namespace lmms
{

HarmonicExciterControls::HarmonicExciterControls(HarmonicExciter* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void HarmonicExciterControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void HarmonicExciterControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
