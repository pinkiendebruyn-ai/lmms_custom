#ifndef LMMS_AMPCABSIM_CONTROLS_H
#define LMMS_AMPCABSIM_CONTROLS_H

#include "EffectControls.h"
#include "AmpCabSimControlDialog.h"

namespace lmms
{

class AmpCabSim;

class AmpCabSimControls : public EffectControls
{
	Q_OBJECT
public:
	AmpCabSimControls(AmpCabSim* effect);
	~AmpCabSimControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "AmpCabSimControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::AmpCabSimControlDialog(this);
	}
	int controlCount() override { return 8; }

private:
	AmpCabSim* m_effect;

	IntModel m_amp_modeModel;
	FloatModel m_driveModel;
	FloatModel m_bass_dbModel;
	FloatModel m_mid_dbModel;
	FloatModel m_treble_dbModel;
	IntModel m_cab_typeModel;
	FloatModel m_out_gain_dbModel;
	FloatModel m_mixModel;

	friend class gui::AmpCabSimControlDialog;
	friend class AmpCabSim;
};

} // namespace lmms

#endif // LMMS_AmpCabSim_CONTROLS_H
