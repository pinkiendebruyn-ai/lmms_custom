#ifndef LMMS_GROSSBEAT_CONTROLS_H
#define LMMS_GROSSBEAT_CONTROLS_H

#include "EffectControls.h"
#include "GrossBeatControlDialog.h"

namespace lmms
{

class GrossBeat;

class GrossBeatControls : public EffectControls
{
	Q_OBJECT
public:
	GrossBeatControls(GrossBeat* effect);
	~GrossBeatControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "GrossBeatControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::GrossBeatControlDialog(this);
	}
	int controlCount() override { return 6; }

private:
	GrossBeat* m_effect;

	IntModel m_time_presetModel;
	IntModel m_gate_presetModel;
	FloatModel m_time_amtModel;
	FloatModel m_vol_amtModel;
	FloatModel m_smooth_msModel;
	FloatModel m_mixModel;

	friend class gui::GrossBeatControlDialog;
	friend class GrossBeat;
};

} // namespace lmms

#endif // LMMS_GrossBeat_CONTROLS_H
