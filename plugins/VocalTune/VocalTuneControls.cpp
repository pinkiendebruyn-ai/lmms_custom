#include "VocalTuneControls.h"
#include "VocalTune.h"

namespace lmms
{

VocalTuneControls::VocalTuneControls(VocalTune* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_root_keyModel(0, 0, 11, this, tr("Root Key")),
	m_scaleModel(0, 0, 11, this, tr("Scale")),
	m_retune_msModel(0.0, 0.0, 500.0, 1.0, this, tr("Retune (ms)")),
	m_correctionModel(0.5, 0.0, 1.0, 0.001, this, tr("Correction")),
	m_formant_stModel(0.5, 0.0, 1.0, 0.001, this, tr("Formant Shift")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix"))
{
}

void VocalTuneControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_root_keyModel.saveSettings(doc, _this, "root_key");
	m_scaleModel.saveSettings(doc, _this, "scale");
	m_retune_msModel.saveSettings(doc, _this, "retune_ms");
	m_correctionModel.saveSettings(doc, _this, "correction");
	m_formant_stModel.saveSettings(doc, _this, "formant_st");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void VocalTuneControls::loadSettings(const QDomElement& _this)
{
	m_root_keyModel.loadSettings(_this, "root_key");
	m_scaleModel.loadSettings(_this, "scale");
	m_retune_msModel.loadSettings(_this, "retune_ms");
	m_correctionModel.loadSettings(_this, "correction");
	m_formant_stModel.loadSettings(_this, "formant_st");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
