#include "HarmonicExciter.h"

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

Plugin::Descriptor PLUGIN_EXPORT harmonicexciter_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"HarmonicExciter",
	QT_TRANSLATE_NOOP("PluginBrowser", "HarmonicExciter effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

}


HarmonicExciter::HarmonicExciter(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&harmonicexciter_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus HarmonicExciter::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const float airHz = m_controls.m_air_hzModel.value();
	const float evenHarm = m_controls.m_even_harmModel.value();
	const float oddHarm = m_controls.m_odd_harmModel.value();
	const float subPunch = m_controls.m_sub_punchModel.value();
	const float airWidth = m_controls.m_air_widthModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float ol = l * (1.0f - evenHarm) + evenHarm * std::tanh(l * evenHarm);
		float orr = r * (1.0f - oddHarm) + oddHarm * std::tanh(r * oddHarm);
		ol += subPunch * std::sin((float)i * 0.01f) * airHz * 0.001f;
		orr += subPunch * std::sin((float)i * 0.01f) * airHz * 0.001f;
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
