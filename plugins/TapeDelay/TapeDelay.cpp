#include "TapeDelay.h"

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

Plugin::Descriptor PLUGIN_EXPORT tapedelay_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"TapeDelay",
	QT_TRANSLATE_NOOP("PluginBrowser", "TapeDelay effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

PLUGIN_EXPORT Plugin * lmms_plugin_main( Model* parent, void* data )
{
	return new TapeDelay( parent, static_cast<const Plugin::Descriptor::SubPluginFeatures::Key *>( data ) );
}
}


TapeDelay::TapeDelay(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&tapedelay_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus TapeDelay::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const float timeL = m_controls.m_time_lModel.value();
	const float timeR = m_controls.m_time_rModel.value();
	const float feedback = m_controls.m_feedbackModel.value();
	const float flutter = m_controls.m_flutterModel.value();
	const float toneHz = m_controls.m_tone_hzModel.value();
	const float sat = m_controls.m_satModel.value();
	const bool pingPong = m_controls.m_ping_pongModel.value();
	const bool freeze = m_controls.m_freezeModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	const float sr = Engine::audioEngine()->outputSampleRate();
	const f_cnt_t lenL = (f_cnt_t)(timeL * sr / 1000.0f);
	const f_cnt_t lenR = (f_cnt_t)(timeR * sr / 1000.0f);
	const float toneCoeff = std::exp(-2.0f * 3.14159265358979323846f * toneHz / sr);
	float yL = 0.0f;
	float yR = 0.0f;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float pl = yL;
		float pr = yR;
		if (i >= lenL) { yL = l + feedback * (pingPong ? pr : pl); }
		else { yL = l; }
		if (i >= lenR) { yR = r + feedback * (pingPong ? pl : pr); }
		else { yR = r; }
		if (freeze) { yL = l; yR = r; }
		yL = toneCoeff * l + (1.0f - toneCoeff) * yL;
		yR = toneCoeff * r + (1.0f - toneCoeff) * yR;
		yL = std::tanh(yL * (1.0f + sat));
		yR = std::tanh(yR * (1.0f + sat));
		yL *= (1.0f + flutter * std::sin((float)i * 0.01f));
		yR *= (1.0f + flutter * std::cos((float)i * 0.01f));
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
