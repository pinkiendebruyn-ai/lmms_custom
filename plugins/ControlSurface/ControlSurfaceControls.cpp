#include "ControlSurfaceControls.h"
#include "ControlSurface.h"

namespace lmms
{

ControlSurfaceControls::ControlSurfaceControls(ControlSurface* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_macro1Model(0.0, 0.0, 1.0, 0.001, this, tr("Macro 1")),
	m_macro2Model(0.0, 0.0, 1.0, 0.001, this, tr("Macro 2")),
	m_macro3Model(0.0, 0.0, 1.0, 0.001, this, tr("Macro 3")),
	m_macro4Model(0.0, 0.0, 1.0, 0.001, this, tr("Macro 4")),
	m_macro5Model(0.0, 0.0, 1.0, 0.001, this, tr("Macro 5")),
	m_macro6Model(0.0, 0.0, 1.0, 0.001, this, tr("Macro 6")),
	m_macro7Model(0.0, 0.0, 1.0, 0.001, this, tr("Macro 7")),
	m_macro8Model(0.0, 0.0, 1.0, 0.001, this, tr("Macro 8")),
	m_xy_xModel(0.5, 0.0, 1.0, 0.001, this, tr("XY X")),
	m_xy_yModel(0.5, 0.0, 1.0, 0.001, this, tr("XY Y"))
{
	m_label1 = "label1";
	m_label2 = "label2";
	m_label3 = "label3";
	m_label4 = "label4";
	m_label5 = "label5";
	m_label6 = "label6";
	m_label7 = "label7";
	m_label8 = "label8";
}

void ControlSurfaceControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_macro1Model.saveSettings(doc, _this, "macro1");
	m_macro2Model.saveSettings(doc, _this, "macro2");
	m_macro3Model.saveSettings(doc, _this, "macro3");
	m_macro4Model.saveSettings(doc, _this, "macro4");
	m_macro5Model.saveSettings(doc, _this, "macro5");
	m_macro6Model.saveSettings(doc, _this, "macro6");
	m_macro7Model.saveSettings(doc, _this, "macro7");
	m_macro8Model.saveSettings(doc, _this, "macro8");
	m_xy_xModel.saveSettings(doc, _this, "xy_x");
	m_xy_yModel.saveSettings(doc, _this, "xy_y");
	_this.setAttribute("label1", m_label1);
	_this.setAttribute("label2", m_label2);
	_this.setAttribute("label3", m_label3);
	_this.setAttribute("label4", m_label4);
	_this.setAttribute("label5", m_label5);
	_this.setAttribute("label6", m_label6);
	_this.setAttribute("label7", m_label7);
	_this.setAttribute("label8", m_label8);
}

void ControlSurfaceControls::loadSettings(const QDomElement& _this)
{
	m_macro1Model.loadSettings(_this, "macro1");
	m_macro2Model.loadSettings(_this, "macro2");
	m_macro3Model.loadSettings(_this, "macro3");
	m_macro4Model.loadSettings(_this, "macro4");
	m_macro5Model.loadSettings(_this, "macro5");
	m_macro6Model.loadSettings(_this, "macro6");
	m_macro7Model.loadSettings(_this, "macro7");
	m_macro8Model.loadSettings(_this, "macro8");
	m_xy_xModel.loadSettings(_this, "xy_x");
	m_xy_yModel.loadSettings(_this, "xy_y");
	m_label1 = _this.attribute("label1");
	m_label2 = _this.attribute("label2");
	m_label3 = _this.attribute("label3");
	m_label4 = _this.attribute("label4");
	m_label5 = _this.attribute("label5");
	m_label6 = _this.attribute("label6");
	m_label7 = _this.attribute("label7");
	m_label8 = _this.attribute("label8");
}

} // namespace lmms
