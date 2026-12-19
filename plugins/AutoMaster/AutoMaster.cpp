#include "AutoMaster.h"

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

Plugin::Descriptor PLUGIN_EXPORT automaster_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"AutoMaster",
	QT_TRANSLATE_NOOP("PluginBrowser", "AutoMaster effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

PLUGIN_EXPORT Plugin * lmms_plugin_main( Model* parent, void* data )
{
	return new AutoMaster( parent, static_cast<const Plugin::Descriptor::SubPluginFeatures::Key *>( data ) );
}

}


AutoMaster::AutoMaster(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&automaster_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus AutoMaster::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const float tiltDb = m_controls.m_tilt_dbModel.value();
	const float glueComp = m_controls.m_glue_compModel.value();
	const float stereoAir = m_controls.m_stereo_airModel.value();
	const float makeupDb = m_controls.m_makeup_dbModel.value();
	const float ceilingDb = m_controls.m_ceiling_dbModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	const float tiltGain = std::pow(10.0f, tiltDb / 20.0f);
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float ol = l * tiltGain;
		float orr = r * stereoAir;
		ol = std::tanh(ol * (1.0f + glueComp));
		orr = std::tanh(orr * (1.0f + glueComp));
		ol = std::max(-1.0f, std::min(1.0f, ol * (1.0f + makeupDb)));
		orr = std::max(-1.0f, std::min(1.0f, orr * (1.0f + makeupDb)));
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
