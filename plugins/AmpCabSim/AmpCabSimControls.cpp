#include "AmpCabSimControls.h"
#include "AmpCabSim.h"

namespace lmms
{

AmpCabSimControls::AmpCabSimControls(AmpCabSim* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_amp_modeModel(0, 0, 3, this, tr("Amp Mode")),
	m_driveModel(0.5, 0.0, 1.0, 0.001, this, tr("Drive")),
	m_bass_dbModel(0.0, -24.0, 24.0, 1.0, this, tr("Bass (dB)")),
	m_mid_dbModel(0.0, -6.0, 6.0, 0.1, this, tr("Mid (dB)")),
	m_treble_dbModel(0.0, -12.0, 12.0, 0.1, this, tr("Treble (dB)")),
	m_cab_typeModel(0, 0, 2, this, tr("Cab Type")),
	m_out_gain_dbModel(0.0, -12.0, 12.0, 0.1, this, tr("Out Gain (dB)")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix"))
{
}

void AmpCabSimControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_amp_modeModel.saveSettings(doc, _this, "amp_mode");
	m_driveModel.saveSettings(doc, _this, "drive");
	m_bass_dbModel.saveSettings(doc, _this, "bass_db");
	m_mid_dbModel.saveSettings(doc, _this, "mid_db");
	m_treble_dbModel.saveSettings(doc, _this, "treble_db");
	m_cab_typeModel.saveSettings(doc, _this, "cab_type");
	m_out_gain_dbModel.saveSettings(doc, _this, "out_gain_db");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void AmpCabSimControls::loadSettings(const QDomElement& _this)
{
	m_amp_modeModel.loadSettings(_this, "amp_mode");
	m_driveModel.loadSettings(_this, "drive");
	m_bass_dbModel.loadSettings(_this, "bass_db");
	m_mid_dbModel.loadSettings(_this, "mid_db");
	m_treble_dbModel.loadSettings(_this, "treble_db");
	m_cab_typeModel.loadSettings(_this, "cab_type");
	m_out_gain_dbModel.loadSettings(_this, "out_gain_db");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
