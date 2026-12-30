#include "MultiBandComp.h"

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

Plugin::Descriptor PLUGIN_EXPORT multibandcomp_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"MultiBandComp",
	QT_TRANSLATE_NOOP("PluginBrowser", "MultiBandComp effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

PLUGIN_EXPORT Plugin * lmms_plugin_main( Model* parent, void* data )
{
	return new MultiBandCompEffect( parent, static_cast<const Plugin::Descriptor::SubPluginFeatures::Key *>( data ) );
}
}


MultiBandCompEffect::MultiBandCompEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&multibandcomp_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus MultiBandCompEffect::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const float lowX = m_controls.m_low_xoverModel.value();
	const float highX = m_controls.m_high_xoverModel.value();
	const float downAmt = m_controls.m_down_amtModel.value();
	const float upAmt = m_controls.m_up_amtModel.value();
	const float lowGain = m_controls.m_low_gainModel.value();
	const float midGain = m_controls.m_mid_gainModel.value();
	const float highGain = m_controls.m_high_gainModel.value();
	const int scCh = static_cast<int>(m_controls.m_sidechain_chModel.value());
	const float sc = Engine::mixer()->sidechainLevel(scCh);
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float nl = l;
		float nr = r;
		if (l < lowX) { nl *= (1.0f - downAmt * sc) * lowGain; }
		else if (l > highX) { nl *= (1.0f - upAmt * sc) * highGain; }
		else { nl *= midGain; }
		if (r < lowX) { nr *= (1.0f - downAmt * sc) * lowGain; }
		else if (r > highX) { nr *= (1.0f - upAmt * sc) * highGain; }
		else { nr *= midGain; }
		buf[i][0] = d * l + w * nl;
		buf[i][1] = d * r + w * nr;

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
