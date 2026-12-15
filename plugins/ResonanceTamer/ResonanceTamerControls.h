#ifndef LMMS_RESONANCETAMER_CONTROLS_H
#define LMMS_RESONANCETAMER_CONTROLS_H

#include "EffectControls.h"
#include "ResonanceTamerControlDialog.h"

namespace lmms
{

class ResonanceTamer;

class ResonanceTamerControls : public EffectControls
{
	Q_OBJECT
public:
	ResonanceTamerControls(ResonanceTamer* effect);
	~ResonanceTamerControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "ResonanceTamerControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::ResonanceTamerControlDialog(this);
	}
	int controlCount() override { return 6; }

private:
	ResonanceTamer* m_effect;

	IntModel m_focus_modeModel;
	FloatModel m_depthModel;
	FloatModel m_thresh_dbModel;
	FloatModel m_q_sharpnessModel;
	FloatModel m_speedModel;
	FloatModel m_mixModel;

	friend class gui::ResonanceTamerControlDialog;
	friend class ResonanceTamer;
};

} // namespace lmms

#endif // LMMS_ResonanceTamer_CONTROLS_H
