#include "PatcherRackControls.h"
#include "PatcherRack.h"

namespace lmms
{

PatcherRackControls::PatcherRackControls(PatcherRack* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_split_modeModel(0, 0, 2, this, tr("Split Mode")),
	m_low_xoverModel(1000.0, 0.0, 5000.0, 1.0, this, tr("Low Xover (Hz)")),
	m_high_xoverModel(5000.0, 0.0, 20000.0, 1.0, this, tr("High Xover (Hz)")),
	m_path_a_driveModel(0.5, 0.0, 1.0, 0.001, this, tr("Path A Drive")),
	m_path_a_lvlModel(1.0, 0.0, 1.0, 0.001, this, tr("Path A Level")),
	m_path_b_driveModel(0.5, 0.0, 1.0, 0.001, this, tr("Path B Drive")),
	m_path_b_lvlModel(1.0, 0.0, 1.0, 0.001, this, tr("Path B Level")),
	m_path_c_driveModel(0.5, 0.0, 1.0, 0.001, this, tr("Path C Drive")),
	m_path_c_lvlModel(1.0, 0.0, 1.0, 0.001, this, tr("Path C Level")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix"))
{
}

void PatcherRackControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_split_modeModel.saveSettings(doc, _this, "split_mode");
	m_low_xoverModel.saveSettings(doc, _this, "low_xover");
	m_high_xoverModel.saveSettings(doc, _this, "high_xover");
	m_path_a_driveModel.saveSettings(doc, _this, "path_a_drive");
	m_path_a_lvlModel.saveSettings(doc, _this, "path_a_lvl");
	m_path_b_driveModel.saveSettings(doc, _this, "path_b_drive");
	m_path_b_lvlModel.saveSettings(doc, _this, "path_b_lvl");
	m_path_c_driveModel.saveSettings(doc, _this, "path_c_drive");
	m_path_c_lvlModel.saveSettings(doc, _this, "path_c_lvl");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void PatcherRackControls::loadSettings(const QDomElement& _this)
{
	m_split_modeModel.loadSettings(_this, "split_mode");
	m_low_xoverModel.loadSettings(_this, "low_xover");
	m_high_xoverModel.loadSettings(_this, "high_xover");
	m_path_a_driveModel.loadSettings(_this, "path_a_drive");
	m_path_a_lvlModel.loadSettings(_this, "path_a_lvl");
	m_path_b_driveModel.loadSettings(_this, "path_b_drive");
	m_path_b_lvlModel.loadSettings(_this, "path_b_lvl");
	m_path_c_driveModel.loadSettings(_this, "path_c_drive");
	m_path_c_lvlModel.loadSettings(_this, "path_c_lvl");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
