#ifndef LMMS_CONTROL_SURFACE_CONTROLS_H
#define LMMS_CONTROL_SURFACE_CONTROLS_H

#include "EffectControls.h"
#include "ControlSurfaceControlDialog.h"

namespace lmms
{

class ControlSurface;

class ControlSurfaceControls : public EffectControls
{
	Q_OBJECT
public:
	ControlSurfaceControls(ControlSurface* effect);
	~ControlSurfaceControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "ControlSurfaceControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::ControlSurfaceControlDialog(this);
	}
	int controlCount() override { return 10; }

private:
	ControlSurface* m_effect;
	FloatModel m_macro1Model;
	FloatModel m_macro2Model;
	FloatModel m_macro3Model;
	FloatModel m_macro4Model;
	FloatModel m_macro5Model;
	FloatModel m_macro6Model;
	FloatModel m_macro7Model;
	FloatModel m_macro8Model;
	FloatModel m_xy_xModel;
	FloatModel m_xy_yModel;
	QString m_label1;
	QString m_label2;
	QString m_label3;
	QString m_label4;
	QString m_label5;
	QString m_label6;
	QString m_label7;
	QString m_label8;

	friend class gui::ControlSurfaceControlDialog;
	friend class ControlSurface;
};

} // namespace lmms

#endif // LMMS_CONTROL_SURFACE_CONTROLS_H
