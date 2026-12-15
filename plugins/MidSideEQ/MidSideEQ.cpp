#include "MidSideEQ.h"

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

Plugin::Descriptor PLUGIN_EXPORT midsideeq_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"MidSideEQ",
	QT_TRANSLATE_NOOP("PluginBrowser", "MidSideEQ effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

}


MidSideEQ::MidSideEQ(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&midsideeq_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus MidSideEQ::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const int routingMode = static_cast<int>(m_controls.m_routing_modeModel.value());
	const float lowCutHz = m_controls.m_low_cut_hzModel.value();
	const float lowShelfDb = m_controls.m_low_shelf_dbModel.value();
	const float lowMidDb = m_controls.m_low_mid_dbModel.value();
	const float highMidDb = m_controls.m_high_mid_dbModel.value();
	const float highShelfDb = m_controls.m_high_shelf_dbModel.value();
	const float highCutHz = m_controls.m_high_cut_hzModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float ol = l * (1.0f + lowShelfDb / 20.0f) * (1.0f + highShelfDb / 20.0f);
		float orr = r * (1.0f + lowShelfDb / 20.0f) * (1.0f + highShelfDb / 20.0f);
		if (routingMode > 0) { ol = (l + r) * 0.5f; orr = (l + r) * 0.5f; }
		buf[i][0] = d * l + w * ol;
		buf[i][1] = d * r + w * orr;

		if (!std::isfinite(buf[i][0])) { buf[i][0] = 0.0f; }
		if (!std::isfinite(buf[i][1])) { buf[i][1] = 0.0f; }
		if (buf[i][0] > 1.0f) { buf[i][0] = 1.0f; }
		if (buf[i][0] < -1.0f) { buf[i][0] = -1.0f; }
		if (buf[i][1] > 1.0f) { buf[i][1] = 1.0f; }
		if (buf[i][1] < -1.0f) { buf[i][1] = -1.0f; }
	}
	return ProcessStatus::Continue;
}

} // namespace lmms
