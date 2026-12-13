#ifndef LMMS_TAPEDELAY_CONTROLS_H
#define LMMS_TAPEDELAY_CONTROLS_H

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
	int controlCount() override { return 1; }

private:
	AmpCabSim* m_effect;
	FloatModel m_mixModel;

	friend class gui::AmpCabSimControlDialog;
	friend class AmpCabSim;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_CONTROLS_H
