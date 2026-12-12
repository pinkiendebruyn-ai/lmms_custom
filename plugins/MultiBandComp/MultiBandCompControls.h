#ifndef LMMS_SUBTIGHTENER_CONTROLS_H
#define LMMS_SUBTIGHTENER_CONTROLS_H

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
	int controlCount() override { return 1; }

private:
	MultiBandCompEffect* m_effect;
	FloatModel m_amountModel;

	friend class gui::MultiBandCompControlDialog;
	friend class MultiBandCompEffect;
};

} // namespace lmms

#endif // LMMS_SUBTIGHTENER_CONTROLS_H
