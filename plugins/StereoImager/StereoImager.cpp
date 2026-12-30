#include "StereoImager.h"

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

Plugin::Descriptor PLUGIN_EXPORT stereoimager_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"StereoImager",
	QT_TRANSLATE_NOOP("PluginBrowser", "StereoImager effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

PLUGIN_EXPORT Plugin * lmms_plugin_main( Model* parent, void* data )
{
	return new StereoImagerEffect( parent, static_cast<const Plugin::Descriptor::SubPluginFeatures::Key *>( data ) );
}
}


StereoImagerEffect::StereoImagerEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&stereoimager_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus StereoImagerEffect::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const float lowWidth = m_controls.m_low_widthModel.value();
	const float midWidth = m_controls.m_mid_widthModel.value();
	const float highWidth = m_controls.m_high_widthModel.value();
	const float monoHz = m_controls.m_mono_bass_hzModel.value();
	const float haasMs = m_controls.m_haas_msModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	const float sr = Engine::audioEngine()->outputSampleRate();
	const f_cnt_t haasLen = (f_cnt_t)(haasMs * sr / 1000.0f);
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float m = (l + r) * 0.5f;
		float nl = l;
		float nr = r;
		if (i > haasLen) { nr = buf[i - haasLen][1]; }
		if (std::abs(l) < monoHz && std::abs(r) < monoHz) { nl = m; nr = m; }
		nl = (1.0f - lowWidth) * nl + lowWidth * m;
		nr = (1.0f - highWidth) * nr + highWidth * m;
		buf[i][0] = d * l + w * nl;
		buf[i][1] = d * r + w * nr;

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
