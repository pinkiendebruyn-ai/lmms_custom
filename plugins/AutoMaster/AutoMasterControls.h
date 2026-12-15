#ifndef LMMS_AutoMaster_CONTROLS_H
#define LMMS_AutoMaster_CONTROLS_H

#include "EffectControls.h"
#include "AutoMasterControlDialog.h"

namespace lmms
{

class AutoMaster;

class AutoMasterControls : public EffectControls
{
	Q_OBJECT
public:
	AutoMasterControls(AutoMaster* effect);
	~AutoMasterControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "AutoMasterControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::AutoMasterControlDialog(this);
	}
	int controlCount() override { return 7; }

private:
	AutoMaster* m_effect;

	FloatModel m_target_lufsModel;
	FloatModel m_tilt_dbModel;
	FloatModel m_glue_compModel;
	FloatModel m_stereo_airModel;
	FloatModel m_makeup_dbModel;
	FloatModel m_ceiling_dbModel;
	FloatModel m_mixModel;

	friend class gui::AutoMasterControlDialog;
	friend class AutoMaster;
};

} // namespace lmms

#endif // LMMS_AutoMaster_CONTROLS_H
