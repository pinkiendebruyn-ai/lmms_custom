#include "ReferenceCompareControls.h"
#include "ReferenceCompare.h"

namespace lmms
{

ReferenceCompareControls::ReferenceCompareControls(ReferenceCompare* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_listen_refModel(false, this, tr("Listen to Reference")),
	m_auto_matchModel(true, this, tr("Auto Match")),
	m_ref_trimModel(0.0, -18.0, 6.0, 0.1, this, tr("Ref Trim (dB)")),
	m_loop_refModel(true, this, tr("Loop Reference"))
{
}

void ReferenceCompareControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_listen_refModel.saveSettings(doc, _this, "listen_ref");
	m_auto_matchModel.saveSettings(doc, _this, "auto_match");
	m_ref_trimModel.saveSettings(doc, _this, "ref_trim_db");
	m_loop_refModel.saveSettings(doc, _this, "loop_ref");
}

void ReferenceCompareControls::loadSettings(const QDomElement& _this)
{
	m_listen_refModel.loadSettings(_this, "listen_ref");
	m_auto_matchModel.loadSettings(_this, "auto_match");
	m_ref_trimModel.loadSettings(_this, "ref_trim_db");
	m_loop_refModel.loadSettings(_this, "loop_ref");
}

} // namespace lmms
