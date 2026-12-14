#include "ReferenceCompareControls.h"
#include "ReferenceCompare.h"
#include "ReferenceCompareControlDialog.h"

namespace lmms
{

ReferenceCompareControls::ReferenceCompareControls(ReferenceCompare* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void ReferenceCompareControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void ReferenceCompareControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
