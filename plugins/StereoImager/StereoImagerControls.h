#ifndef LMMS_StereoImager_CONTROLS_H
#define LMMS_StereoImager_CONTROLS_H

#include "EffectControls.h"
#include "StereoImagerControlDialog.h"

namespace lmms
{

class StereoImagerEffect;

class StereoImagerControls : public EffectControls
{
	Q_OBJECT
public:
	StereoImagerControls(StereoImagerEffect* effect);
	~StereoImagerControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "StereoImagerControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::StereoImagerControlDialog(this);
	}
	int controlCount() override { return 6; }

private:
	StereoImagerEffect* m_effect;

	FloatModel m_low_widthModel;
	FloatModel m_mid_widthModel;
	FloatModel m_high_widthModel;
	FloatModel m_mono_bass_hzModel;
	FloatModel m_haas_msModel;
	FloatModel m_mixModel;

	friend class gui::StereoImagerControlDialog;
	friend class StereoImagerEffect;
};

} // namespace lmms

#endif // LMMS_StereoImager_CONTROLS_H
