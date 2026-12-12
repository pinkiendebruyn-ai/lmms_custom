#ifndef LMMS_RAVEPUMP_CONTROLS_H
#define LMMS_RAVEPUMP_CONTROLS_H

#include "EffectControls.h"
#include "TransientShaperControlDialog.h"

namespace lmms
{

class TransientShaperEffect;

class TransientShaperControls : public EffectControls
{
	Q_OBJECT
public:
	TransientShaperControls(TransientShaperEffect* effect);
	~TransientShaperControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "TransientShaperControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::TransientShaperControlDialog(this);
	}
	int controlCount() override { return 1; }

private:
	TransientShaperEffect* m_effect;
	FloatModel m_amountModel;

	friend class gui::TransientShaperControlDialog;
	friend class TransientShaperEffect;
};

} // namespace lmms

#endif // LMMS_RAVEPUMP_CONTROLS_H
