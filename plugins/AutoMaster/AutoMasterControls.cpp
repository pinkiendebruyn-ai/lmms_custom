#include "AutoMasterControls.h"
#include "AutoMaster.h"
#include "AutoMasterControlDialog.h"

namespace lmms
{

AutoMasterControls::AutoMasterControls(AutoMaster* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void AutoMasterControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void AutoMasterControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
