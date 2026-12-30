#include "ConvolutionReverb.h"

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

Plugin::Descriptor PLUGIN_EXPORT convolutionreverb_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"ConvolutionReverb",
	QT_TRANSLATE_NOOP("PluginBrowser", "ConvolutionReverb effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

PLUGIN_EXPORT Plugin * lmms_plugin_main( Model* parent, void* data )
{
	return new ConvolutionReverbEffect( parent, static_cast<const Plugin::Descriptor::SubPluginFeatures::Key *>( data ) );
}
}


ConvolutionReverbEffect::ConvolutionReverbEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&convolutionreverb_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus ConvolutionReverbEffect::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const int mode = static_cast<int>(m_controls.m_modeModel.value());
	const float decay = m_controls.m_decayModel.value();
	const float predelay = m_controls.m_predelayModel.value();
	const float damp = m_controls.m_dampModel.value();
	const float width = m_controls.m_widthModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	const float sr = Engine::audioEngine()->outputSampleRate();
	const float fb = ((1.0f - std::exp(-decay / sr)) * (1.0f - damp)) / 4.0f;
	const f_cnt_t predLen = (f_cnt_t)(predelay * sr);
	float yL = 0.0f;
	float yR = 0.0f;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		if (i < predLen || mode > 0) { yL = l; yR = r; }
		else { yL = l + fb * yL; yR = r + fb * yR; }
		float m = (l + r) * 0.5f;
		yL = (1.0f - width) * yL + width * m;
		yR = (1.0f - width) * yR + width * m;
		buf[i][0] = d * l + w * yL;
		buf[i][1] = d * r + w * yR;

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
