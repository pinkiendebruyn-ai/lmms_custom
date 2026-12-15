#include "ControlSurface.h"

#include "embed.h"
#include "plugin_export.h"
#include "Engine.h"
#include "AudioEngine.h"

#include <cmath>
#include <algorithm>

namespace lmms
{

extern "C"
{

Plugin::Descriptor PLUGIN_EXPORT controlsurface_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"ControlSurface",
	QT_TRANSLATE_NOOP("PluginBrowser", "ControlSurface effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

}


ControlSurface::ControlSurface(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&controlsurface_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus ControlSurface::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	// Pass-through: audio is left untouched.
	return ProcessStatus::Continue;
}

} // namespace lmms
