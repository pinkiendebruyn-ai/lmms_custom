#include "ScriptLabControls.h"
#include "ScriptLab.h"
#include "ScriptLabControlDialog.h"

namespace lmms
{

ScriptLabControls::ScriptLabControls(ScriptLab* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void ScriptLabControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void ScriptLabControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
