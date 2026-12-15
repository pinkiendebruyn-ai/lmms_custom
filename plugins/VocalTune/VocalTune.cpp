#include "VocalTune.h"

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

Plugin::Descriptor PLUGIN_EXPORT vocaltune_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"VocalTune",
	QT_TRANSLATE_NOOP("PluginBrowser", "VocalTune effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

}


VocalTune::VocalTune(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&vocaltune_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus VocalTune::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const int rootKey = static_cast<int>(m_controls.m_root_keyModel.value());
	const int scale = static_cast<int>(m_controls.m_scaleModel.value());
	const float retuneMs = m_controls.m_retune_msModel.value();
	const float correction = m_controls.m_correctionModel.value();
	const float formantSt = m_controls.m_formant_stModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float ol = l * (1.0f - correction) + correction * std::tanh(l * correction);
		float orr = r * (1.0f - correction) + correction * std::tanh(r * correction);
		ol += std::sin((float)i * 0.01f) * retuneMs * 0.001f;
		orr += std::sin((float)i * 0.01f) * retuneMs * 0.001f;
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
