#include "CosmicHallControls.h"
#include "CosmicHall.h"

namespace lmms
{

CosmicHallControls::CosmicHallControls(CosmicHall* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_sizeModel(8, 2, 32, this, tr("Size")),
	m_decayModel(2.0, 0.0, 10.0, 0.1, this, tr("Decay (s)")),
	m_shimmerModel(0.5, 0.0, 1.0, 0.001, this, tr("Shimmer")),
	m_shimmer_pitchModel(0.5, 0.0, 1.0, 0.001, this, tr("Shimmer Pitch")),
	m_predelayModel(0.2, 0.0, 1.0, 0.01, this, tr("Predelay (s)")),
	m_dampModel(0.5, 0.0, 1.0, 0.001, this, tr("Damp")),
	m_freezeModel(false, this, tr("Freeze")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix")),
{
}

void CosmicHallControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_sizeModel.saveSettings(doc, _this, "size");
	m_decayModel.saveSettings(doc, _this, "decay");
	m_shimmerModel.saveSettings(doc, _this, "shimmer");
	m_shimmer_pitchModel.saveSettings(doc, _this, "shimmer_pitch");
	m_predelayModel.saveSettings(doc, _this, "predelay");
	m_dampModel.saveSettings(doc, _this, "damp");
	m_freezeModel.saveSettings(doc, _this, "freeze");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void CosmicHallControls::loadSettings(const QDomElement& _this)
{
	m_sizeModel.loadSettings(_this, "size");
	m_decayModel.loadSettings(_this, "decay");
	m_shimmerModel.loadSettings(_this, "shimmer");
	m_shimmer_pitchModel.loadSettings(_this, "shimmer_pitch");
	m_predelayModel.loadSettings(_this, "predelay");
	m_dampModel.loadSettings(_this, "damp");
	m_freezeModel.loadSettings(_this, "freeze");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
