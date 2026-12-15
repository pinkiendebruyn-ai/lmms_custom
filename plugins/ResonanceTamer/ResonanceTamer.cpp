#include "ResonanceTamer.h"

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

Plugin::Descriptor PLUGIN_EXPORT resonancetamer_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"ResonanceTamer",
	QT_TRANSLATE_NOOP("PluginBrowser", "ResonanceTamer effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

}


ResonanceTamer::ResonanceTamer(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&resonancetamer_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus ResonanceTamer::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const int focusMode = static_cast<int>(m_controls.m_focus_modeModel.value());
	const float depth = m_controls.m_depthModel.value();
	const float threshDb = m_controls.m_thresh_dbModel.value();
	const float qSharpness = m_controls.m_q_sharpnessModel.value();
	const float speed = m_controls.m_speedModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float ol = l * (1.0f - depth) + depth * std::tanh(l * qSharpness);
		float orr = r * (1.0f - depth) + depth * std::tanh(r * qSharpness);
		if (focusMode > 0 && (std::abs(ol) < std::pow(10.0f, threshDb / 20.0f))) { ol = 0.0f; orr = 0.0f; }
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
