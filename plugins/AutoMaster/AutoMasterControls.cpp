#include "AutoMasterControls.h"
#include "AutoMaster.h"

namespace lmms
{

AutoMasterControls::AutoMasterControls(AutoMaster* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_target_lufsModel(-11.0, -18.0, -6.0, 0.1, this, tr("Target LUFS")),
	m_tilt_dbModel(0.0, -6.0, 6.0, 0.1, this, tr("Tilt (dB)")),
	m_glue_compModel(0.35, 0.0, 1.0, 0.001, this, tr("Glue Comp")),
	m_stereo_airModel(1.1, 0.0, 1.5, 0.001, this, tr("Stereo Air")),
	m_makeup_dbModel(2.0, -12.0, 18.0, 0.1, this, tr("Makeup (dB)")),
	m_ceiling_dbModel(-0.3, -2.0, -0.1, 0.1, this, tr("Ceiling (dB)")),
	m_mixModel(1.0, 0.0, 1.0, 0.001, this, tr("Mix"))
{
}

void AutoMasterControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_target_lufsModel.saveSettings(doc, _this, "target_lufs");
	m_tilt_dbModel.saveSettings(doc, _this, "tilt_db");
	m_glue_compModel.saveSettings(doc, _this, "glue_comp");
	m_stereo_airModel.saveSettings(doc, _this, "stereo_air");
	m_makeup_dbModel.saveSettings(doc, _this, "makeup_db");
	m_ceiling_dbModel.saveSettings(doc, _this, "ceiling_db");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void AutoMasterControls::loadSettings(const QDomElement& _this)
{
	m_target_lufsModel.loadSettings(_this, "target_lufs");
	m_tilt_dbModel.loadSettings(_this, "tilt_db");
	m_glue_compModel.loadSettings(_this, "glue_comp");
	m_stereo_airModel.loadSettings(_this, "stereo_air");
	m_makeup_dbModel.loadSettings(_this, "makeup_db");
	m_ceiling_dbModel.loadSettings(_this, "ceiling_db");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
