#ifndef LMMS_TAPEDELAY_CONTROLS_H
#define LMMS_TAPEDELAY_CONTROLS_H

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
	int controlCount() override { return 1; }

private:
	ControlSurface* m_effect;
	FloatModel m_mixModel;

	friend class gui::ControlSurfaceControlDialog;
	friend class ControlSurface;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_CONTROLS_H
