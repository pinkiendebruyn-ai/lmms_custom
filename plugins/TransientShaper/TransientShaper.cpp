#include "TransientShaper.h"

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

Plugin::Descriptor PLUGIN_EXPORT transientshaper_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"TransientShaper",
	QT_TRANSLATE_NOOP("PluginBrowser", "TransientShaper effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

PLUGIN_EXPORT Plugin * lmms_plugin_main( Model* parent, void* data )
{
	return new TransientShaperEffect( parent, static_cast<const Plugin::Descriptor::SubPluginFeatures::Key *>( data ) );
}
}


TransientShaperEffect::TransientShaperEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&transientshaper_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus TransientShaperEffect::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const float attack = m_controls.m_attackModel.value();
	const float sustain = m_controls.m_sustainModel.value();
	const float sensitivity = m_controls.m_sensitivityModel.value();
	const bool softClip = m_controls.m_soft_clipModel.value();
	const float outGain = m_controls.m_out_gainModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	float env = 1.0f;
	const float atkEnv = std::exp(-attack / 1000.0f);
	const float susEnv = (sustain > 0.0f) ? std::exp(-sustain / 1000.0f) : 1.0f;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float al = std::abs(l);
		float ar = std::abs(r);
		env += ((al > env) ? (al - env) : (env - al)) * atkEnv * susEnv;
		float nl = l * env * sensitivity * outGain;
		float nr = r * env * sensitivity * outGain;
		if (softClip) { nl = std::tanh(nl); nr = std::tanh(nr); }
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
