#include "PatcherRack.h"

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

Plugin::Descriptor PLUGIN_EXPORT patcherrack_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"PatcherRack",
	QT_TRANSLATE_NOOP("PluginBrowser", "PatcherRack effect."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

}


PatcherRack::PatcherRack(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&patcherrack_plugin_descriptor, parent, key),
	m_controls(this)
{
}

Effect::ProcessStatus PatcherRack::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	const int splitMode = static_cast<int>(m_controls.m_split_modeModel.value());
	const float lowXover = m_controls.m_low_xoverModel.value();
	const float highXover = m_controls.m_high_xoverModel.value();
	const float pathADrive = m_controls.m_path_a_driveModel.value();
	const float pathALvl = m_controls.m_path_a_lvlModel.value();
	const float pathBDrive = m_controls.m_path_b_driveModel.value();
	const float pathBLvl = m_controls.m_path_b_lvlModel.value();
	const float pathCDrive = m_controls.m_path_c_driveModel.value();
	const float pathCLvl = m_controls.m_path_c_lvlModel.value();
	const float mix = m_controls.m_mixModel.value() / 100.0f;
	const float d = 1.0f - mix;
	const float w = mix;
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		const float l = buf[i][0];
		const float r = buf[i][1];
		float ol = l;
		float orr = r;
		if (l < lowXover) { ol = l * (1.0f - pathADrive) + pathADrive * l; }
		if (r > highXover) { orr = r * (1.0f - pathBDrive) + pathBDrive * r; }
		ol *= pathALvl;
		orr *= pathCLvl;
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
