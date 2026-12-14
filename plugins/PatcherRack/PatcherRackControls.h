#ifndef LMMS_TAPEDELAY_CONTROLS_H
#define LMMS_TAPEDELAY_CONTROLS_H

#include "EffectControls.h"
#include "PatcherRackControlDialog.h"

namespace lmms
{

class PatcherRack;

class PatcherRackControls : public EffectControls
{
	Q_OBJECT
public:
	PatcherRackControls(PatcherRack* effect);
	~PatcherRackControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "PatcherRackControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::PatcherRackControlDialog(this);
	}
	int controlCount() override { return 1; }

private:
	PatcherRack* m_effect;
	FloatModel m_mixModel;

	friend class gui::PatcherRackControlDialog;
	friend class PatcherRack;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_CONTROLS_H
