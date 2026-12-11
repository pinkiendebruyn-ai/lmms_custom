#include "SubTightener.h"

#include "embed.h"
#include "plugin_export.h"

namespace lmms
{

extern "C"
{
Plugin::Descriptor PLUGIN_EXPORT subtightener_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"SubTightener",
	QT_TRANSLATE_NOOP("PluginBrowser", "SubTightener effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};
}


SubTightenerEffect::SubTightenerEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&subtightener_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus SubTightenerEffect::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const float amt = m_controls.m_amountModel.value() / 100.0f;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		buf[i][0] *= (1.0f - 0.5f * amt);
		buf[i][1] *= (1.0f - 0.5f * amt);
	}
	return ProcessStatus::Continue;
}

} // namespace lmms
