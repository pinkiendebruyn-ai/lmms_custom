#include "MidSideEQControls.h"
#include "MidSideEQ.h"
#include "MidSideEQControlDialog.h"

namespace lmms
{

MidSideEQControls::MidSideEQControls(MidSideEQ* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void MidSideEQControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void MidSideEQControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
