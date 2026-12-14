#include "ControlSurfaceControls.h"
#include "ControlSurface.h"
#include "ControlSurfaceControlDialog.h"

namespace lmms
{

ControlSurfaceControls::ControlSurfaceControls(ControlSurface* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mixModel(50.0f, 0.0f, 100.0f, 0.1f, effect)
{
}

void ControlSurfaceControls::saveSettings(QDomDocument& doc, QDomElement& parent)
{
	m_mixModel.saveSettings(doc, parent, "mix");
}

void ControlSurfaceControls::loadSettings(const QDomElement& parent)
{
	m_mixModel.loadSettings(parent, "mix");
}

} // namespace lmms
