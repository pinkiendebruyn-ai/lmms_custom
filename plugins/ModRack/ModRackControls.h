#ifndef LMMS_MODRACK_CONTROLS_H
#define LMMS_MODRACK_CONTROLS_H

#include "EffectControls.h"
#include "ModRackControlDialog.h"

namespace lmms
{

class ModRack;

class ModRackControls : public EffectControls
{
	Q_OBJECT
public:
	ModRackControls(ModRack* effect);
	~ModRackControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "ModRackControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::ModRackControlDialog(this);
	}
	int controlCount() override { return 6; }

private:
	ModRack* m_effect;

	IntModel m_modeModel;
	FloatModel m_rate_hzModel;
	FloatModel m_depthModel;
	FloatModel m_feedbackModel;
	FloatModel m_stereo_phaseModel;
	FloatModel m_mixModel;

	friend class gui::ModRackControlDialog;
	friend class ModRack;
};

} // namespace lmms

#endif // LMMS_ModRack_CONTROLS_H
