#include "RavePump.h"

#include "embed.h"
#include "plugin_export.h"
#include "Engine.h"
#include "AudioEngine.h"
#include "Mixer.h"

#include <cmath>
#include <algorithm>

namespace lmms
{

extern "C"
{

Plugin::Descriptor PLUGIN_EXPORT ravepump_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"RavePump",
	QT_TRANSLATE_NOOP("PluginBrowser", "RavePump effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

PLUGIN_EXPORT Plugin * lmms_plugin_main( Model* parent, void* data )
{
	return new RavePumpEffect( parent, static_cast<const Plugin::Descriptor::SubPluginFeatures::Key *>( data ) );
}
}


RavePumpEffect::RavePumpEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&ravepump_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus RavePumpEffect::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const float depth = m_controls.m_depthModel.value();
	const float shape = m_controls.m_shapeModel.value();
	const int syncDiv = static_cast<int>(m_controls.m_sync_divModel.value());
	const float attackMs = m_controls.m_attack_msModel.value();
	const float releaseMs = m_controls.m_release_msModel.value();
	const int scCh = static_cast<int>(m_controls.m_sidechain_chModel.value());
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	const float syncRate = 1.0f / (float)syncDiv;
	const float scTarget = 1.0f - depth * Engine::mixer()->sidechainLevel(scCh);
	float scGain = 1.0f;
	const float scCoeff = (1.0f - std::exp(-shape * 0.05f)) * syncRate;
	const float atkEnv = std::exp(-attackMs / 1000.0f);
	const float relEnv = std::exp(-releaseMs / 1000.0f);
	const f_cnt_t atkLen = (f_cnt_t)(attackMs * Engine::audioEngine()->framesPerPeriod() / 1000.0f);
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		scGain += (scTarget - scGain) * scCoeff;
		if (i < atkLen) { scGain += (scTarget - scGain) * (1.0f - atkEnv) * 0.5f; }
		else { scGain += (scTarget - scGain) * relEnv * 0.5f; }
		buf[i][0] = d * l + w * (l * scGain);
		buf[i][1] = d * r + w * (r * scGain);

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
