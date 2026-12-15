#ifndef LMMS_AcidShaper_CONTROLS_H
#define LMMS_AcidShaper_CONTROLS_H

#include "EffectControls.h"
#include "AcidShaperControlDialog.h"

namespace lmms
{

class AcidShaperEffect;

class AcidShaperControls : public EffectControls
{
	Q_OBJECT
public:
	AcidShaperControls(AcidShaperEffect* effect);
	~AcidShaperControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "AcidShaperControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::AcidShaperControlDialog(this);
	}
	int controlCount() override { return 5; }

private:
	AcidShaperEffect* m_effect;

	FloatModel m_driveModel;
	FloatModel m_wavefoldModel;
	FloatModel m_res_peakModel;
	FloatModel m_cutoffModel;
	FloatModel m_mixModel;

	friend class gui::AcidShaperControlDialog;
	friend class AcidShaperEffect;
};

} // namespace lmms

#endif // LMMS_AcidShaper_CONTROLS_H
