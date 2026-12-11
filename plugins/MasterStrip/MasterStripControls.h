#ifndef LMMS_MASTERSTRIP_CONTROLS_H
#define LMMS_MASTERSTRIP_CONTROLS_H

#include "EffectControls.h"
#include "MasterStripControlDialog.h"

namespace lmms
{

class MasterStripEffect;

class MasterStripControls : public EffectControls
{
	Q_OBJECT
public:
	MasterStripControls(MasterStripEffect* effect);
	~MasterStripControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "MasterStripControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::MasterStripControlDialog(this);
	}
	int controlCount() override { return 1; }

private:
	MasterStripEffect* m_effect;
	FloatModel m_amountModel;

	friend class gui::MasterStripControlDialog;
	friend class MasterStripEffect;
};

} // namespace lmms

#endif // LMMS_MASTERSTRIP_CONTROLS_H
