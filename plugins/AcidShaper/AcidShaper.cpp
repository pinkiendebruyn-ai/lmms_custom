#include "AcidShaper.h"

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

Plugin::Descriptor PLUGIN_EXPORT acidshaper_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"AcidShaper",
	QT_TRANSLATE_NOOP("PluginBrowser", "AcidShaper effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

PLUGIN_EXPORT Plugin * lmms_plugin_main( Model* parent, void* data )
{
	return new AcidShaperEffect( parent, static_cast<const Plugin::Descriptor::SubPluginFeatures::Key *>( data ) );
}

}


AcidShaperEffect::AcidShaperEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&acidshaper_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus AcidShaperEffect::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const float sr = Engine::audioEngine()->outputSampleRate();
	const float cutoff = m_controls.m_cutoffModel.value();
	const float resPeak = m_controls.m_res_peakModel.value();
	const float drive = m_controls.m_driveModel.value();
	const float wavefold = m_controls.m_wavefoldModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	const float fc = cutoff > 0.0f ? cutoff : sr * 0.49f;
	const float a = std::exp(-2.0f * 3.14159265358979323846f * fc / sr);
	float zL = 0.0f;
	float zR = 0.0f;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		const float pL = zL;
		const float pR = zR;
		zL = a * l + (1.0f - a) * pL;
		zR = a * r + (1.0f - a) * pR;
		zL += resPeak * (zL - pL);
		zR += resPeak * (zR - pR);
		const float thr = 0.5f * (1.0f + wavefold);
		if (std::abs(zL) > thr) { zL = -zL; }
		if (std::abs(zR) > thr) { zR = -zR; }
		zL = std::tanh(zL * (1.0f + drive));
		zR = std::tanh(zR * (1.0f + drive));
		buf[i][0] = d * l + w * zL;
		buf[i][1] = d * r + w * zR;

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
