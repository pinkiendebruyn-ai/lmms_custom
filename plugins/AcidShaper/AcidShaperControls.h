#ifndef LMMS_ACIDSHAPER_CONTROLS_H
#define LMMS_ACIDSHAPER_CONTROLS_H

#include "EffectControls.h"
#include "AcidShaperControlDialog.h"

namespace lmms
{

class AcidShaperEffect;

class AcidShaperControls : public EffectControls
{
	Q_OBJECT
public:
	AcidShaperControls(AcidShaperEffect* effect);
	~AcidShaperControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "AcidShaperControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::AcidShaperControlDialog(this);
	}
	int controlCount() override { return 1; }

private:
	AcidShaperEffect* m_effect;
	FloatModel m_amountModel;

	friend class gui::AcidShaperControlDialog;
	friend class AcidShaperEffect;
};

} // namespace lmms

#endif // LMMS_ACIDSHAPER_CONTROLS_H
