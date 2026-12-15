#include "CosmicHall.h"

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

Plugin::Descriptor PLUGIN_EXPORT cosmichall_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"CosmicHall",
	QT_TRANSLATE_NOOP("PluginBrowser", "CosmicHall effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

}


CosmicHall::CosmicHall(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&cosmichall_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus CosmicHall::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const int N = static_cast<int>(m_controls.m_sizeModel.value());
	const float decay = m_controls.m_decayModel.value();
	const float shimmer = m_controls.m_shimmerModel.value();
	const float shimmerPitch = m_controls.m_shimmer_pitchModel.value();
	const float predelay = m_controls.m_predelayModel.value();
	const float damp = m_controls.m_dampModel.value();
	const bool freeze = m_controls.m_freezeModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	const float sr = Engine::audioEngine()->outputSampleRate();
	const float fb = ((1.0f - std::exp(-decay / sr)) * (1.0f - damp)) / (float)(N > 0 ? N : 1);
	const f_cnt_t predLen = (f_cnt_t)(predelay * sr);
	float yL = 0.0f;
	float yR = 0.0f;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float ol = l;
		float orr = r;
		if (i < predLen) { ol = l; orr = r; }
		else { ol = l + fb * yL; orr = r + fb * yR; }
		if (freeze) { ol = l; orr = r; }
		float m = (l + r) * 0.5f;
		ol = (1.0f - shimmer) * ol + shimmer * (shimmerPitch * m);
		orr = (1.0f - shimmer) * orr + shimmer * (shimmerPitch * m);
		yL = ol;
		yR = orr;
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
