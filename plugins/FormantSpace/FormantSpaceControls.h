#ifndef LMMS_SUBTIGHTENER_CONTROLS_H
#define LMMS_SUBTIGHTENER_CONTROLS_H

#include "EffectControls.h"
#include "FormantSpaceControlDialog.h"

namespace lmms
{

class FormantSpaceEffect;

class FormantSpaceControls : public EffectControls
{
	Q_OBJECT
public:
	FormantSpaceControls(FormantSpaceEffect* effect);
	~FormantSpaceControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "FormantSpaceControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::FormantSpaceControlDialog(this);
	}
	int controlCount() override { return 1; }

private:
	FormantSpaceEffect* m_effect;
	FloatModel m_amountModel;

	friend class gui::FormantSpaceControlDialog;
	friend class FormantSpaceEffect;
};

} // namespace lmms

#endif // LMMS_SUBTIGHTENER_CONTROLS_H
