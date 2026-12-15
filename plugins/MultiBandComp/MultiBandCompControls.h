#ifndef LMMS_MultiBandComp_CONTROLS_H
#define LMMS_MultiBandComp_CONTROLS_H

#include "EffectControls.h"
#include "MultiBandCompControlDialog.h"

namespace lmms
{

class MultiBandCompEffect;

class MultiBandCompControls : public EffectControls
{
	Q_OBJECT
public:
	MultiBandCompControls(MultiBandCompEffect* effect);
	~MultiBandCompControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "MultiBandCompControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::MultiBandCompControlDialog(this);
	}
	int controlCount() override { return 9; }

private:
	MultiBandCompEffect* m_effect;

	FloatModel m_low_xoverModel;
	FloatModel m_high_xoverModel;
	FloatModel m_down_amtModel;
	FloatModel m_up_amtModel;
	FloatModel m_low_gainModel;
	FloatModel m_mid_gainModel;
	FloatModel m_high_gainModel;
	IntModel m_sidechain_chModel;
	FloatModel m_mixModel;

	friend class gui::MultiBandCompControlDialog;
	friend class MultiBandCompEffect;
};

} // namespace lmms

#endif // LMMS_MultiBandComp_CONTROLS_H
