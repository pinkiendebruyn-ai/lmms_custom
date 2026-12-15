#include "AcidShaperControls.h"
#include "AcidShaper.h"

namespace lmms
{

AcidShaperControls::AcidShaperControls(AcidShaperEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_driveModel(0.5, 0.0, 1.0, 0.001, this, tr("Drive")),
	m_wavefoldModel(0.0, 0.0, 1.0, 0.001, this, tr("Wavefold")),
	m_res_peakModel(0.7, 0.0, 1.0, 0.001, this, tr("Resonance Peak")),
	m_cutoffModel(5000.0, 20.0, 20000.0, 1.0, this, tr("Cutoff (Hz)")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix")),
{
}

void AcidShaperControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_driveModel.saveSettings(doc, _this, "drive");
	m_wavefoldModel.saveSettings(doc, _this, "wavefold");
	m_res_peakModel.saveSettings(doc, _this, "res_peak");
	m_cutoffModel.saveSettings(doc, _this, "cutoff");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void AcidShaperControls::loadSettings(const QDomElement& _this)
{
	m_driveModel.loadSettings(_this, "drive");
	m_wavefoldModel.loadSettings(_this, "wavefold");
	m_res_peakModel.loadSettings(_this, "res_peak");
	m_cutoffModel.loadSettings(_this, "cutoff");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
