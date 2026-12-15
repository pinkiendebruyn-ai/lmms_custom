#include "TapeDelayControls.h"
#include "TapeDelay.h"

namespace lmms
{

TapeDelayControls::TapeDelayControls(TapeDelay* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_time_lModel(100.0, 0.0, 1000.0, 1.0, this, tr("Time L (ms)")),
	m_time_rModel(100.0, 0.0, 1000.0, 1.0, this, tr("Time R (ms)")),
	m_ping_pongModel(false, this, tr("Ping Pong")),
	m_feedbackModel(0.5, 0.0, 1.0, 0.001, this, tr("Feedback")),
	m_flutterModel(0.5, 0.0, 1.0, 0.001, this, tr("Flutter")),
	m_tone_hzModel(1000.0, 0.0, 20000.0, 1.0, this, tr("Tone (Hz)")),
	m_satModel(0.5, 0.0, 1.0, 0.001, this, tr("Sat")),
	m_freezeModel(false, this, tr("Freeze")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix")),
{
}

void TapeDelayControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_time_lModel.saveSettings(doc, _this, "time_l");
	m_time_rModel.saveSettings(doc, _this, "time_r");
	m_ping_pongModel.saveSettings(doc, _this, "ping_pong");
	m_feedbackModel.saveSettings(doc, _this, "feedback");
	m_flutterModel.saveSettings(doc, _this, "flutter");
	m_tone_hzModel.saveSettings(doc, _this, "tone_hz");
	m_satModel.saveSettings(doc, _this, "sat");
	m_freezeModel.saveSettings(doc, _this, "freeze");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void TapeDelayControls::loadSettings(const QDomElement& _this)
{
	m_time_lModel.loadSettings(_this, "time_l");
	m_time_rModel.loadSettings(_this, "time_r");
	m_ping_pongModel.loadSettings(_this, "ping_pong");
	m_feedbackModel.loadSettings(_this, "feedback");
	m_flutterModel.loadSettings(_this, "flutter");
	m_tone_hzModel.loadSettings(_this, "tone_hz");
	m_satModel.loadSettings(_this, "sat");
	m_freezeModel.loadSettings(_this, "freeze");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
