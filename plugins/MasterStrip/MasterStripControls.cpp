#include "MasterStripControls.h"
#include "MasterStrip.h"

namespace lmms
{

MasterStripControls::MasterStripControls(MasterStripEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_hpf_hzModel(1000.0, 20.0, 20000.0, 1.0, this, tr("HPF (Hz)")),
	m_tilt_dbModel(0.0, -12.0, 12.0, 0.1, this, tr("Tilt (dB)")),
	m_comp_threshModel(0.5, 0.0, 1.0, 0.001, this, tr("Comp Threshold")),
	m_glue_ratioModel(1.0, 0.0, 5.0, 0.1, this, tr("Glue Ratio")),
	m_sat_driveModel(0.5, 0.0, 1.0, 0.001, this, tr("Sat Drive")),
	m_ceilingModel(1.0, 0.0, 1.0, 0.001, this, tr("Ceiling")),
{
}

void MasterStripControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_hpf_hzModel.saveSettings(doc, _this, "hpf_hz");
	m_tilt_dbModel.saveSettings(doc, _this, "tilt_db");
	m_comp_threshModel.saveSettings(doc, _this, "comp_thresh");
	m_glue_ratioModel.saveSettings(doc, _this, "glue_ratio");
	m_sat_driveModel.saveSettings(doc, _this, "sat_drive");
	m_ceilingModel.saveSettings(doc, _this, "ceiling");
}

void MasterStripControls::loadSettings(const QDomElement& _this)
{
	m_hpf_hzModel.loadSettings(_this, "hpf_hz");
	m_tilt_dbModel.loadSettings(_this, "tilt_db");
	m_comp_threshModel.loadSettings(_this, "comp_thresh");
	m_glue_ratioModel.loadSettings(_this, "glue_ratio");
	m_sat_driveModel.loadSettings(_this, "sat_drive");
	m_ceilingModel.loadSettings(_this, "ceiling");
}

} // namespace lmms
