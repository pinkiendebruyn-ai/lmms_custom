#include "GlitchTape.h"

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

Plugin::Descriptor PLUGIN_EXPORT glitchtape_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"GlitchTape",
	QT_TRANSLATE_NOOP("PluginBrowser", "GlitchTape effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

}


GlitchTape::GlitchTape(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&glitchtape_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus GlitchTape::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const float rate = m_controls.m_rateModel.value();
	const float brake = m_controls.m_brakeModel.value();
	const float brakeSpeed = m_controls.m_brake_speedModel.value();
	const float crush = m_controls.m_crushModel.value();
	const float wow = m_controls.m_wowModel.value();
	const float flutter = m_controls.m_flutterModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	const float stutterLen = std::max(1.0f, 1.0f / rate);
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float ol = l * (1.0f + wow * std::sin((float)i * 0.01f));
		float orr = r * (1.0f + flutter * std::cos((float)i * 0.01f));
		if (((float)i / stutterLen) - std::floor((float)i / stutterLen) > 0.5f) { ol = 0.0f; orr = 0.0f; }
		if (brake > 0.0f) { float env = std::max(0.0f, 1.0f - brakeSpeed * brake); ol *= env; orr *= env; }
		ol *= (1.0f - crush * 0.5f);
		orr *= (1.0f - crush * 0.5f);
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
