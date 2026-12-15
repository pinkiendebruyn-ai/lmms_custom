#include "GrossBeat.h"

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

Plugin::Descriptor PLUGIN_EXPORT grossbeat_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"GrossBeat",
	QT_TRANSLATE_NOOP("PluginBrowser", "GrossBeat effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

}


GrossBeat::GrossBeat(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&grossbeat_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus GrossBeat::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const int timePreset = static_cast<int>(m_controls.m_time_presetModel.value());
	const int gatePreset = static_cast<int>(m_controls.m_gate_presetModel.value());
	const float timeAmt = m_controls.m_time_amtModel.value();
	const float volAmt = m_controls.m_vol_amtModel.value();
	const float smoothMs = m_controls.m_smooth_msModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	const f_cnt_t smoothLen = (f_cnt_t)(smoothMs * Engine::audioEngine()->outputSampleRate() / 1000.0f);
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float ol = (i % (f_cnt_t)(gatePreset > 0 ? gatePreset : 1)) == 0 ? l * (1.0f - timeAmt) + timeAmt * l : l;
		float orr = (i % (f_cnt_t)(gatePreset > 0 ? gatePreset : 1)) == 0 ? r * (1.0f - volAmt) + volAmt * r : r;
		if (i > smoothLen) { ol *= (1.0f - timeAmt); orr *= (1.0f - volAmt); }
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
