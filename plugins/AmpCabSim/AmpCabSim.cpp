#include "AmpCabSim.h"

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

Plugin::Descriptor PLUGIN_EXPORT ampcabsim_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"AmpCabSim",
	QT_TRANSLATE_NOOP("PluginBrowser", "AmpCabSim effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

PLUGIN_EXPORT Plugin * lmms_plugin_main( Model* parent, void* data )
{
	return new AmpCabSim( parent, static_cast<const Plugin::Descriptor::SubPluginFeatures::Key *>( data ) );
}

}


AmpCabSim::AmpCabSim(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&ampcabsim_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus AmpCabSim::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const int ampMode = static_cast<int>(m_controls.m_amp_modeModel.value());
	const int cabType = static_cast<int>(m_controls.m_cab_typeModel.value());
	const float drive = m_controls.m_driveModel.value();
	const float bassDb = m_controls.m_bass_dbModel.value();
	const float midDb = m_controls.m_mid_dbModel.value();
	const float trebleDb = m_controls.m_treble_dbModel.value();
	const float outGainDb = m_controls.m_out_gain_dbModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	float lGain = std::pow(10.0f, bassDb / 20.0f);
	float rGain = std::pow(10.0f, trebleDb / 20.0f);
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float ol = l * (1.0f - drive) + drive * std::tanh(l * (1.0f + drive));
		float orr = r * (1.0f - drive) + drive * std::tanh(r * (1.0f + drive));
		ol *= lGain;
		orr *= rGain;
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
