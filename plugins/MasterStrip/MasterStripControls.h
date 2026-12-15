#ifndef LMMS_MasterStrip_CONTROLS_H
#define LMMS_MasterStrip_CONTROLS_H

#include "EffectControls.h"
#include "MasterStripControlDialog.h"

namespace lmms
{

class MasterStripEffect;

class MasterStripControls : public EffectControls
{
	Q_OBJECT
public:
	MasterStripControls(MasterStripEffect* effect);
	~MasterStripControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "MasterStripControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::MasterStripControlDialog(this);
	}
	int controlCount() override { return 6; }

private:
	MasterStripEffect* m_effect;

	FloatModel m_hpf_hzModel;
	FloatModel m_tilt_dbModel;
	FloatModel m_comp_threshModel;
	FloatModel m_glue_ratioModel;
	FloatModel m_sat_driveModel;
	FloatModel m_ceilingModel;

	friend class gui::MasterStripControlDialog;
	friend class MasterStripEffect;
};

} // namespace lmms

#endif // LMMS_MasterStrip_CONTROLS_H
