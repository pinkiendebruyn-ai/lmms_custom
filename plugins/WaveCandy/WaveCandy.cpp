#include "WaveCandy.h"

#include "embed.h"
#include "plugin_export.h"

namespace lmms
{

extern "C"
{

Plugin::Descriptor PLUGIN_EXPORT wavecandy_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"WaveCandy",
	QT_TRANSLATE_NOOP("PluginBrowser", "Wave candy visualizer with multiple display modes."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

}


WaveCandy::WaveCandy(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&wavecandy_plugin_descriptor, parent, key),
	m_controls(this)
{
	m_ring.fill(0.0f);
}

Effect::ProcessStatus WaveCandy::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		m_ring[m_ringPos] = buf[i][0];
		m_ringPos = (m_ringPos + 1) % m_ring.size();
	}
	return ProcessStatus::Continue;
}

} // namespace lmms
