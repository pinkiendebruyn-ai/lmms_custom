#ifndef LMMS_MIDSIDEEQ_CONTROLS_H
#define LMMS_MIDSIDEEQ_CONTROLS_H

#include "EffectControls.h"
#include "MidSideEQControlDialog.h"

namespace lmms
{

class MidSideEQ;

class MidSideEQControls : public EffectControls
{
	Q_OBJECT
public:
	MidSideEQControls(MidSideEQ* effect);
	~MidSideEQControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "MidSideEQControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::MidSideEQControlDialog(this);
	}
	int controlCount() override { return 8; }

private:
	MidSideEQ* m_effect;

	IntModel m_routing_modeModel;
	FloatModel m_low_cut_hzModel;
	FloatModel m_low_shelf_dbModel;
	FloatModel m_low_mid_dbModel;
	FloatModel m_high_mid_dbModel;
	FloatModel m_high_shelf_dbModel;
	FloatModel m_high_cut_hzModel;
	FloatModel m_mixModel;

	friend class gui::MidSideEQControlDialog;
	friend class MidSideEQ;
};

} // namespace lmms

#endif // LMMS_MidSideEQ_CONTROLS_H
