#include "MasterStrip.h"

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

Plugin::Descriptor PLUGIN_EXPORT masterstrip_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"MasterStrip",
	QT_TRANSLATE_NOOP("PluginBrowser", "MasterStrip effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

PLUGIN_EXPORT Plugin * lmms_plugin_main( Model* parent, void* data )
{
	return new MasterStripEffect( parent, static_cast<const Plugin::Descriptor::SubPluginFeatures::Key *>( data ) );
}
}


MasterStripEffect::MasterStripEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&masterstrip_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus MasterStripEffect::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const float hpfHz = m_controls.m_hpf_hzModel.value();
	const float tiltDb = m_controls.m_tilt_dbModel.value();
	const float compThresh = m_controls.m_comp_threshModel.value();
	const float glueRatio = m_controls.m_glue_ratioModel.value();
	const float satDrive = m_controls.m_sat_driveModel.value();
	const float ceiling = m_controls.m_ceilingModel.value();
	const float sr = Engine::audioEngine()->outputSampleRate();
	const float hpfCoeff = std::exp(-2.0f * 3.14159265358979323846f * hpfHz / sr);
	const float tiltGain = std::pow(10.0f, tiltDb / 20.0f);
	float hpL = 0.0f;
	float hpR = 0.0f;
	float glueL = 1.0f;
	float glueR = 1.0f;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float yl = hpfCoeff * l + (1.0f - hpfCoeff) * hpL;
		float yr = hpfCoeff * r + (1.0f - hpfCoeff) * hpR;
		yl *= tiltGain;
		yr *= tiltGain;
		float gl = 1.0f;
		float gr = 1.0f;
		float al = std::abs(yl);
		float ar = std::abs(yr);
		if (al > compThresh) { gl = compThresh / al; }
		if (ar > compThresh) { gr = compThresh / ar; }
		glueL += (gl - glueL) * glueRatio * 0.1f;
		glueR += (gr - glueR) * glueRatio * 0.1f;
		yl *= glueL;
		yr *= glueR;
		yl = std::tanh(yl * (1.0f + satDrive));
		yr = std::tanh(yr * (1.0f + satDrive));
		yl = std::max(-1.0f, std::min(1.0f, yl * ceiling));
		yr = std::max(-1.0f, std::min(1.0f, yr * ceiling));
		buf[i][0] = yl;
		buf[i][1] = yr;
		hpL = yl;
		hpR = yr;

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
