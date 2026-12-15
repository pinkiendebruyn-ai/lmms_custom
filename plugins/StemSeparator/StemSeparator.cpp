#include "StemSeparator.h"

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

Plugin::Descriptor PLUGIN_EXPORT stemseparator_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"StemSeparator",
	QT_TRANSLATE_NOOP("PluginBrowser", "StemSeparator effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

}


StemSeparator::StemSeparator(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&stemseparator_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus StemSeparator::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const float bassGain = m_controls.m_bass_gainModel.value();
	const float vocalGain = m_controls.m_vocal_gainModel.value();
	const float drumsGain = m_controls.m_drums_gainModel.value();
	const float otherGain = m_controls.m_other_gainModel.value();
	const float xoverHz = m_controls.m_xover_hzModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float bass = (l < xoverHz) ? l : 0.0f;
		float drums = (r > xoverHz) ? r : 0.0f;
		float vocal = (l + r) * 0.5f;
		float other = (l - r) * 0.5f;
		float ol = bass * bassGain + vocal * vocalGain;
		float orr = drums * drumsGain + other * otherGain;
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
