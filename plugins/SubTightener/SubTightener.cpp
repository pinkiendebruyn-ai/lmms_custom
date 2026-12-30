#include "SubTightener.h"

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

PLUGIN_EXPORT Plugin * lmms_plugin_main( Model* parent, void* data )
{
	return new SubTightenerEffect( parent, static_cast<const Plugin::Descriptor::SubPluginFeatures::Key *>( data ) );
}
}


SubTightenerEffect::SubTightenerEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&subtightener_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus SubTightenerEffect::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const float monoHz = m_controls.m_mono_hzModel.value();
	const float punch = m_controls.m_punchModel.value();
	const float mudCut = m_controls.m_mud_cutModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	const float sr = Engine::audioEngine()->outputSampleRate();
	float phase = 0.0f;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float m = (l + r) * 0.5f;
		phase += 2.0f * 3.14159265358979323846f * monoHz / (2.0f * sr);
		float sub = std::sin(phase) * punch;
		float mud = m * mudCut * std::exp(-((m - 240.0f) * (m - 240.0f)) / 100.0f);
		float mm = m - mud + sub;
		buf[i][0] = d * l + w * mm;
		buf[i][1] = d * r + w * mm;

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
