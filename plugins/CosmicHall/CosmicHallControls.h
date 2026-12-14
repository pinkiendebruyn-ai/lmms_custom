#ifndef LMMS_TAPEDELAY_CONTROLS_H
#define LMMS_TAPEDELAY_CONTROLS_H

#include "EffectControls.h"
#include "CosmicHallControlDialog.h"

namespace lmms
{

class CosmicHall;

class CosmicHallControls : public EffectControls
{
	Q_OBJECT
public:
	CosmicHallControls(CosmicHall* effect);
	~CosmicHallControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "CosmicHallControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::CosmicHallControlDialog(this);
	}
	int controlCount() override { return 1; }

private:
	CosmicHall* m_effect;
	FloatModel m_mixModel;

	friend class gui::CosmicHallControlDialog;
	friend class CosmicHall;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_CONTROLS_H
