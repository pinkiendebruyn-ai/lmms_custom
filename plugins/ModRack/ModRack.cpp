#include "ModRack.h"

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

Plugin::Descriptor PLUGIN_EXPORT modrack_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"ModRack",
	QT_TRANSLATE_NOOP("PluginBrowser", "ModRack effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

}


ModRack::ModRack(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&modrack_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus ModRack::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const int mode = static_cast<int>(m_controls.m_modeModel.value());
	const float rateHz = m_controls.m_rate_hzModel.value();
	const float depth = m_controls.m_depthModel.value();
	const float feedback = m_controls.m_feedbackModel.value();
	const float stereoPhase = m_controls.m_stereo_phaseModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	float phase = 0.0f;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		phase += 2.0f * 3.14159265358979323846f * rateHz / Engine::audioEngine()->outputSampleRate();
		float ol = l;
		float orr = r;
		if (mode != 1) { ol *= (1.0f - depth) + depth; orr *= (1.0f - depth) + depth; }
		if (mode != 3) { ol *= (1.0f - feedback) + feedback; orr *= (1.0f - feedback) + feedback; }
		ol += stereoPhase * std::sin(phase) * 0.5f;
		orr += stereoPhase * std::cos(phase) * 0.5f;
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
