#include "SubTightenerControls.h"
#include "SubTightener.h"

namespace lmms
{

SubTightenerControls::SubTightenerControls(SubTightenerEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_mono_hzModel(200.0, 20.0, 2000.0, 1.0, this, tr("Mono Hz")),
	m_punchModel(0.5, 0.0, 1.0, 0.001, this, tr("Punch")),
	m_mud_cutModel(0.5, 0.0, 1.0, 0.001, this, tr("Mud Cut")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix")),
{
}

void SubTightenerControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_mono_hzModel.saveSettings(doc, _this, "mono_hz");
	m_punchModel.saveSettings(doc, _this, "punch");
	m_mud_cutModel.saveSettings(doc, _this, "mud_cut");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void SubTightenerControls::loadSettings(const QDomElement& _this)
{
	m_mono_hzModel.loadSettings(_this, "mono_hz");
	m_punchModel.loadSettings(_this, "punch");
	m_mud_cutModel.loadSettings(_this, "mud_cut");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
