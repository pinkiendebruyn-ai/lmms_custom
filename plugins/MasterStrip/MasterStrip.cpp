#include "MasterStrip.h"

#include "embed.h"
#include "plugin_export.h"

namespace lmms
{

extern "C"
{
Plugin::Descriptor PLUGIN_EXPORT masterstrip_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"MasterStrip",
	QT_TRANSLATE_NOOP("PluginBrowser", "MasterStrip effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};
}


MasterStripEffect::MasterStripEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&masterstrip_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus MasterStripEffect::processImpl(SampleFrame* buf, const f_cnt_t frames)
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
