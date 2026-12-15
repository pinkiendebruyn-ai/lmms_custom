#include "GlitchTapeControls.h"
#include "GlitchTape.h"

namespace lmms
{

GlitchTapeControls::GlitchTapeControls(GlitchTape* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_rateModel(50.0, 0.0, 1000.0, 1.0, this, tr("Rate")),
	m_brakeModel(0.5, 0.0, 1.0, 0.001, this, tr("Brake")),
	m_brake_speedModel(0.5, 0.0, 1.0, 0.001, this, tr("Brake Speed")),
	m_crushModel(0.5, 0.0, 1.0, 0.001, this, tr("Crush")),
	m_wowModel(0.5, 0.0, 1.0, 0.001, this, tr("Wow")),
	m_flutterModel(0.5, 0.0, 1.0, 0.001, this, tr("Flutter")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix")),
{
}

void GlitchTapeControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_rateModel.saveSettings(doc, _this, "rate");
	m_brakeModel.saveSettings(doc, _this, "brake");
	m_brake_speedModel.saveSettings(doc, _this, "brake_speed");
	m_crushModel.saveSettings(doc, _this, "crush");
	m_wowModel.saveSettings(doc, _this, "wow");
	m_flutterModel.saveSettings(doc, _this, "flutter");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void GlitchTapeControls::loadSettings(const QDomElement& _this)
{
	m_rateModel.loadSettings(_this, "rate");
	m_brakeModel.loadSettings(_this, "brake");
	m_brake_speedModel.loadSettings(_this, "brake_speed");
	m_crushModel.loadSettings(_this, "crush");
	m_wowModel.loadSettings(_this, "wow");
	m_flutterModel.loadSettings(_this, "flutter");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
