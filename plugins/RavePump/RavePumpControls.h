#ifndef LMMS_RAVEPUMP_CONTROLS_H
#define LMMS_RAVEPUMP_CONTROLS_H

#include "EffectControls.h"
#include "RavePumpControlDialog.h"

namespace lmms
{

class RavePumpEffect;

class RavePumpControls : public EffectControls
{
	Q_OBJECT
public:
	RavePumpControls(RavePumpEffect* effect);
	~RavePumpControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "RavePumpControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::RavePumpControlDialog(this);
	}
	int controlCount() override { return 1; }

private:
	RavePumpEffect* m_effect;
	FloatModel m_amountModel;

	friend class gui::RavePumpControlDialog;
	friend class RavePumpEffect;
};

} // namespace lmms

#endif // LMMS_RAVEPUMP_CONTROLS_H
