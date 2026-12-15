#ifndef LMMS_CosmicHall_CONTROLS_H
#define LMMS_CosmicHall_CONTROLS_H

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
	int controlCount() override { return 8; }

private:
	CosmicHall* m_effect;

	IntModel m_sizeModel;
	FloatModel m_decayModel;
	FloatModel m_shimmerModel;
	FloatModel m_shimmer_pitchModel;
	FloatModel m_predelayModel;
	FloatModel m_dampModel;
	BoolModel m_freezeModel;
	FloatModel m_mixModel;

	friend class gui::CosmicHallControlDialog;
	friend class CosmicHall;
};

} // namespace lmms

#endif // LMMS_CosmicHall_CONTROLS_H
