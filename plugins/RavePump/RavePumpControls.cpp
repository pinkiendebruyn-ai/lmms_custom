#include "RavePumpControls.h"
#include "RavePump.h"

namespace lmms
{

RavePumpControls::RavePumpControls(RavePumpEffect* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_depthModel(0.5, 0.0, 1.0, 0.001, this, tr("Depth")),
	m_shapeModel(0.5, 0.0, 1.0, 0.001, this, tr("Shape")),
	m_sync_divModel(4, 1, 16, this, tr("Sync Div")),
	m_attack_msModel(10.0, 0.0, 2000.0, 1.0, this, tr("Attack (ms)")),
	m_release_msModel(100.0, 0.0, 5000.0, 1.0, this, tr("Release (ms)")),
	m_sidechain_chModel(0, 0, 63, this, tr("Sidechain Ch")),
	m_mixModel(100.0, 0.0, 100.0, 1.0, this, tr("Mix")),
{
}

void RavePumpControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_depthModel.saveSettings(doc, _this, "depth");
	m_shapeModel.saveSettings(doc, _this, "shape");
	m_sync_divModel.saveSettings(doc, _this, "sync_div");
	m_attack_msModel.saveSettings(doc, _this, "attack_ms");
	m_release_msModel.saveSettings(doc, _this, "release_ms");
	m_sidechain_chModel.saveSettings(doc, _this, "sidechain_ch");
	m_mixModel.saveSettings(doc, _this, "mix");
}

void RavePumpControls::loadSettings(const QDomElement& _this)
{
	m_depthModel.loadSettings(_this, "depth");
	m_shapeModel.loadSettings(_this, "shape");
	m_sync_divModel.loadSettings(_this, "sync_div");
	m_attack_msModel.loadSettings(_this, "attack_ms");
	m_release_msModel.loadSettings(_this, "release_ms");
	m_sidechain_chModel.loadSettings(_this, "sidechain_ch");
	m_mixModel.loadSettings(_this, "mix");
}

} // namespace lmms
