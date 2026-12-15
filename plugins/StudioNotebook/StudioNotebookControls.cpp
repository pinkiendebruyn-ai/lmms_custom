#include "StudioNotebookControls.h"
#include "StudioNotebook.h"

namespace lmms
{

StudioNotebookControls::StudioNotebookControls(StudioNotebook* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_auto_scrollModel(false, this, tr("Auto Scroll")),
	m_active_tabModel(0, 0, 3, this, tr("Active Tab"))
{
	m_tabHtml[0] = QString();
	m_tabHtml[1] = QString();
	m_tabHtml[2] = QString();
	m_tabHtml[3] = QString();
}

void StudioNotebookControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_auto_scrollModel.saveSettings(doc, _this, "auto_scroll");
	m_active_tabModel.saveSettings(doc, _this, "active_tab");
	_this.setAttribute("tab0_html", m_tabHtml[0]);
	_this.setAttribute("tab1_html", m_tabHtml[1]);
	_this.setAttribute("tab2_html", m_tabHtml[2]);
	_this.setAttribute("tab3_html", m_tabHtml[3]);
}

void StudioNotebookControls::loadSettings(const QDomElement& _this)
{
	m_auto_scrollModel.loadSettings(_this, "auto_scroll");
	m_active_tabModel.loadSettings(_this, "active_tab");
	m_tabHtml[0] = _this.attribute("tab0_html");
	m_tabHtml[1] = _this.attribute("tab1_html");
	m_tabHtml[2] = _this.attribute("tab2_html");
	m_tabHtml[3] = _this.attribute("tab3_html");
}

} // namespace lmms
