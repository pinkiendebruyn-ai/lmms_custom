#include "TransientShaperControls.h"
#include "TransientShaper.h"

namespace lmms
{

TransientShaperControls::TransientShaperControls(TransientShaperEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_attackModel(10.0, 0.0, 1000.0, 1.0, this, tr("Attack (ms)")),
	m_sustainModel(100.0, 0.0, 1000.0, 1.0, this, tr("Sustain (ms)")),
	m_sensitivityModel(0.5, 0.0, 1.0, 0.001, this, tr("Sensitivity")),
	m_soft_clipModel(false, this, tr("Soft Clip")),
	m_out_gainModel(1.0, 0.0, 2.0, 0.01, this, tr("Out Gain")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix")),
{
}

void TransientShaperControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_attackModel.saveSettings(doc, _this, "attack");
	m_sustainModel.saveSettings(doc, _this, "sustain");
	m_sensitivityModel.saveSettings(doc, _this, "sensitivity");
	m_soft_clipModel.saveSettings(doc, _this, "soft_clip");
	m_out_gainModel.saveSettings(doc, _this, "out_gain");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void TransientShaperControls::loadSettings(const QDomElement& _this)
{
	m_attackModel.loadSettings(_this, "attack");
	m_sustainModel.loadSettings(_this, "sustain");
	m_sensitivityModel.loadSettings(_this, "sensitivity");
	m_soft_clipModel.loadSettings(_this, "soft_clip");
	m_out_gainModel.loadSettings(_this, "out_gain");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
