#include "StudioNotebookControls.h"
#include "StudioNotebook.h"
#include "StudioNotebookControlDialog.h"

namespace lmms
{

StudioNotebookControls::StudioNotebookControls(StudioNotebook* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void StudioNotebookControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void StudioNotebookControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
