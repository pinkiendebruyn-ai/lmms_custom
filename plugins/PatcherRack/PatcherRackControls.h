#ifndef LMMS_PATCHERRACK_CONTROLS_H
#define LMMS_PATCHERRACK_CONTROLS_H

#include "EffectControls.h"
#include "PatcherRackControlDialog.h"

namespace lmms
{

class PatcherRack;

class PatcherRackControls : public EffectControls
{
	Q_OBJECT
public:
	PatcherRackControls(PatcherRack* effect);
	~PatcherRackControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "PatcherRackControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::PatcherRackControlDialog(this);
	}
	int controlCount() override { return 10; }

private:
	PatcherRack* m_effect;

	IntModel m_split_modeModel;
	FloatModel m_low_xoverModel;
	FloatModel m_high_xoverModel;
	FloatModel m_path_a_driveModel;
	FloatModel m_path_a_lvlModel;
	FloatModel m_path_b_driveModel;
	FloatModel m_path_b_lvlModel;
	FloatModel m_path_c_driveModel;
	FloatModel m_path_c_lvlModel;
	FloatModel m_mixModel;

	friend class gui::PatcherRackControlDialog;
	friend class PatcherRack;
};

} // namespace lmms

#endif // LMMS_PatcherRack_CONTROLS_H
