#include "StudioNotebook.h"

#include "embed.h"
#include "plugin_export.h"

namespace lmms
{

extern "C"
{

Plugin::Descriptor PLUGIN_EXPORT studionotebook_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"StudioNotebook",
	QT_TRANSLATE_NOOP("PluginBrowser", "Studio notebook for lyrics, cues, mix notes, mastering, and links."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

}


StudioNotebook::StudioNotebook(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&studionotebook_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus StudioNotebook::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	(void)buf;
	(void)frames;
	return Effect::ProcessStatus::Continue;
}

} // namespace lmms
