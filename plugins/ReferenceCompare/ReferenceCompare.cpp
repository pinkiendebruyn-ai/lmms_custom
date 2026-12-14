#include "ReferenceCompare.h"

#include "embed.h"
#include "plugin_export.h"

namespace lmms
{

extern "C"
{
Plugin::Descriptor PLUGIN_EXPORT referencecompare_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"ReferenceCompare",
	QT_TRANSLATE_NOOP("PluginBrowser", "Tempo-synced stereo tape delay."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};
}


ReferenceCompare::ReferenceCompare(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&referencecompare_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus ReferenceCompare::processImpl(SampleFrame* buf, const f_cnt_t frames)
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
