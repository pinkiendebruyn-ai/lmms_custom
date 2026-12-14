#include "ControlSurface.h"

#include "embed.h"
#include "plugin_export.h"

namespace lmms
{

extern "C"
{
Plugin::Descriptor PLUGIN_EXPORT controlsurface_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"ControlSurface",
	QT_TRANSLATE_NOOP("PluginBrowser", "Tempo-synced stereo tape delay."),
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
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		buf[i][0] *= (1.0f - 0.5f * mix);
		buf[i][1] *= (1.0f - 0.5f * mix);
	}
	return ProcessStatus::Continue;
}

} // namespace lmms
